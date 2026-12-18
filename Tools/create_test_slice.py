"""Cria o conteudo de teste da vertical slice em /Game/Jam (greybox, input, dados, Blueprints).

Ja foi executado; serve de referencia. Recusa rodar se os mapas existirem, para nao apagar arte.
"""
import unreal

EAL = unreal.EditorAssetLibrary
TOOLS = unreal.AssetToolsHelpers.get_asset_tools()
ROOT = "/Game/Jam"
CUBE = "/Engine/BasicShapes/Cube"
TEST_CODE = "4071"


def create(path, asset_class, factory):
    folder, name = path.rsplit("/", 1)
    asset = TOOLS.create_asset(name, folder, asset_class, factory)
    if not asset:
        raise RuntimeError("Falha ao criar " + path)
    return asset


def tag(name):
    value = unreal.GameplayTag()
    value.import_text('(TagName="%s")' % name)
    if value.export_text().find(name) < 0:
        raise RuntimeError("Tag inexistente: " + name)
    return value


def tags(*names):
    value = unreal.GameplayTagContainer()
    inner = ",".join('(TagName="%s")' % n for n in names)
    value.import_text("(GameplayTags=(%s))" % inner)
    return value


def configure(target, **values):
    for key, value in values.items():
        target.set_editor_property(key, value)
    return target


# --- Dados

def data(path, cls):
    return create(path, cls, configure(unreal.DataAssetFactory(), data_asset_class=cls))


def make_code_document():
    return configure(
        data(ROOT + "/Data/Documents/DA_Doc_TesteCodigo", unreal.DocumentDefinition),
        document_tag=tag("Doc.Teste.Codigo"), title="Documento de teste",
        body="Senha provisória do cofre: %s" % TEST_CODE,
        period=unreal.JamPeriod.RECOVERY, sort_order=20)


def make_data():
    fuse = configure(
        data(ROOT + "/Data/Items/DA_Item_TesteFusivel", unreal.ItemDefinition),
        item_tag=tag("Item.Teste.Fusivel"), display_name="Fusível",
        description="Item de teste. Ainda funciona.")
    note = configure(
        data(ROOT + "/Data/Documents/DA_Doc_TesteNota", unreal.DocumentDefinition),
        document_tag=tag("Doc.Teste.Nota"), title="Nota do hóspede",
        body="O cofre perdeu energia na noite do colapso.\n\n"
             "Se a porta se abrir para o outro lado, procure um fusível sobre a mesa.",
        period=unreal.JamPeriod.CYBERPUNK, sort_order=10)
    return fuse, note, make_code_document()


# --- Input e Blueprints

def make_input():
    def action(name, value_type):
        return configure(
            create(ROOT + "/Input/" + name, unreal.InputAction, unreal.InputAction_Factory()),
            value_type=value_type)

    digital = unreal.InputActionValueType.BOOLEAN
    actions = {
        "interact_action": action("IA_Interact", digital),
        "cycle_action": action("IA_CycleItem", unreal.InputActionValueType.AXIS1D),
        "journal_action": action("IA_Journal", digital),
        "crouch_action": action("IA_Crouch", digital),
        "pause_action": configure(action("IA_Pause", digital), trigger_when_paused=True),
    }
    context = create(ROOT + "/Input/IMC_Jam", unreal.InputMappingContext, unreal.InputMappingContext_Factory())
    for prop, keys in (("interact_action", ["E"]), ("cycle_action", ["MouseWheelAxis"]),
                       ("journal_action", ["Tab", "J"]), ("crouch_action", ["LeftControl", "C"]),
                       ("pause_action", ["Escape", "P"])):
        for name in keys:
            key = unreal.Key()
            key.import_text(name)
            context.map_key(actions[prop], key)
    return actions, context


def make_blueprints(actions, context):
    def blueprint(name, parent):
        path = ROOT + "/Blueprints/" + name
        asset = create(path, unreal.Blueprint, configure(unreal.BlueprintFactory(), parent_class=parent))
        unreal.BlueprintEditorLibrary.compile_blueprint(asset)
        cls = EAL.load_blueprint_class(path)
        return cls, unreal.get_default_object(cls)

    template = "/Game/FirstPerson/Blueprints/"
    pawn_class, pawn = blueprint("BP_JamCharacter", EAL.load_blueprint_class(template + "BP_FirstPersonCharacter"))
    configure(pawn, jump_max_count=0)
    configure(pawn.character_movement, max_walk_speed=300.0, max_walk_speed_crouched=150.0)
    pawn.capsule_component.set_editor_property("capsule_radius", 25.0)

    player_class, player = blueprint("BP_JamPlayerController", unreal.JamPlayerController)
    configure(player, mapping_contexts=[
        unreal.load_asset("/Game/Input/IMC_Default"), unreal.load_asset("/Game/Input/IMC_MouseLook"), context],
        player_camera_manager_class=EAL.load_blueprint_class(template + "BP_FirstPersonCameraManager"), **actions)

    _, mode = blueprint("BP_JamGameMode", unreal.GameModeBase)
    configure(mode, default_pawn_class=pawn_class, player_controller_class=player_class)


# --- Mapas

def make_window_material():
    """Cor sem iluminacao: faz o papel da paisagem atras da janela."""
    path = ROOT + "/Materials/M_Teste_Janela"
    if EAL.does_asset_exist(path):
        return unreal.load_asset(path)
    material = configure(create(path, unreal.Material, unreal.MaterialFactoryNew()),
                         shading_model=unreal.MaterialShadingModel.MSM_UNLIT)
    lib = unreal.MaterialEditingLibrary
    color = lib.create_material_expression(material, unreal.MaterialExpressionVectorParameter)
    configure(color, parameter_name="Color")
    lib.connect_material_property(color, "", unreal.MaterialProperty.MP_EMISSIVE_COLOR)
    lib.recompile_material(material)
    return material


def make_material(name, color, parent=None):
    path = ROOT + "/Materials/" + name
    material = unreal.load_asset(path) if EAL.does_asset_exist(path) else create(
        path, unreal.MaterialInstanceConstant, unreal.MaterialInstanceConstantFactoryNew())
    lib = unreal.MaterialEditingLibrary
    lib.set_material_instance_parent(material, parent or unreal.load_asset("/Engine/BasicShapes/BasicShapeMaterial"))
    lib.set_material_instance_vector_parameter_value(material, "Color", unreal.LinearColor(*color))
    return material


def spawn(cls, location, yaw=0.0, label=None):
    actor = unreal.get_editor_subsystem(unreal.EditorActorSubsystem).spawn_actor_from_class(
        cls, unreal.Vector(*location), unreal.Rotator(roll=0.0, pitch=0.0, yaw=yaw))
    if label:
        actor.set_actor_label(label)
    return actor


def dress(component, material):
    component.set_static_mesh(unreal.load_asset(CUBE))
    component.set_material(0, material)


def box(label, center, size, material):
    actor = spawn(unreal.StaticMeshActor, center, label=label)
    dress(actor.static_mesh_component, material)
    actor.set_actor_scale3d(unreal.Vector(*[s / 100.0 for s in size]))
    return actor


def interactive(cls, label, slice_tag, center, size, yaw, material, **values):
    actor = spawn(cls, center, yaw, label)
    dress(actor.get_editor_property("mesh"), material)
    actor.set_actor_scale3d(unreal.Vector(*[s / 100.0 for s in size]))
    configure(actor, tags=[slice_tag], **values)
    return actor


def door(material):
    """Entrada do quarto. O jogador escolhe entre as epocas que ja conhece."""
    interactive(unreal.TimeDoor, "Porta_Entrada", "Slice.Door", (-275, -230, 105), (20, 100, 210), 0, material)


def safe(material):
    """O mesmo cofre nas tres epocas: compartilham o fato Game.SafeOpened."""
    actor = interactive(unreal.SafeInteractable, "Teste_Cofre", "Slice.Safe", (217, 15, 101), (50, 50, 50), 180,
                        material, success_message="O cofre se abriu.", code=TEST_CODE,
                        fail_message="Sem energia. O cofre continua trancado.")
    condition = unreal.JamCondition()
    condition.set_editor_property("required_facts", tags("Puzzle.Teste.Painel"))
    actor.set_editor_property("condition", condition)
    hinge, lid = actor.get_editor_property("hinge"), actor.get_editor_property("door_mesh")
    hinge.set_relative_location(unreal.Vector(50, -50, 0), False, False)
    dress(lid, make_material("MI_Teste_Tampa", (0.5, 0.5, 0.5, 1)))
    lid.set_relative_location(unreal.Vector(5, 50, 0), False, False)
    lid.set_relative_scale3d(unreal.Vector(0.1, 1, 1))


def visible_when(actor, *facts):
    """Adiciona o Fact Visibility: o ator so existe depois destes fatos."""
    system = unreal.get_engine_subsystem(unreal.SubobjectDataSubsystem)
    library = unreal.SubobjectDataBlueprintFunctionLibrary
    root = system.k2_gather_subobject_data_for_instance(actor)[0]
    handle, reason = system.add_new_subobject(
        unreal.AddNewSubobjectParams(parent_handle=root, new_class=unreal.FactVisibilityComponent))
    if not library.is_handle_valid(handle):
        raise RuntimeError("Componente nao criado: %s" % reason)
    component = actor.get_component_by_class(unreal.FactVisibilityComponent)
    condition = unreal.JamCondition()
    condition.set_editor_property("required_facts", tags(*facts))
    component.set_editor_property("visible_when", condition)


def code_note(document, material):
    note = interactive(unreal.DocumentPickup, "Teste_Codigo", "Slice.Code", (110, 505, 62), (20, 30, 3), -90,
                       material, document=document)
    visible_when(note, "Puzzle.Teste.Painel")


def room(title, light_color, intensity, wall, prop, view):
    """Quarto de 11 x 5,7 x 3 m, igual nas tres epocas. Medidas em Docs/LEVEL_LAYOUT.md.

    +X aponta para a janela e +Y para a cama: a vista de cima do editor fica igual a planta.
    """
    box("Piso", (0, 0, -10), (590, 1120, 20), prop)
    box("Teto", (0, 0, 310), (590, 1120, 20), wall)
    box("Parede_Bar", (0, -560, 150), (590, 20, 300), wall)
    box("Parede_Cama", (0, 560, 150), (590, 20, 300), wall)
    box("Parede_Entrada", (-295, 0, 150), (20, 1100, 300), wall)

    box("Janela_Peitoril", (295, 0, 30), (20, 1100, 60), wall)
    box("Janela_Verga", (295, 0, 280), (20, 1100, 40), wall)
    for y in (-500, 500):
        box("Janela_Lateral", (295, y, 160), (20, 100, 200), wall)
    for y in (-150, 150):
        box("Janela_Montante", (292, y, 160), (10, 8, 200), wall)
    box("Janela_Paisagem", (302, 0, 160), (4, 900, 200), view)

    box("Banheiro_Parede_Cama", (-110, 404, 150), (10, 292, 300), wall)
    box("Banheiro_Parede_Porta", (-267, 263, 150), (35, 10, 300), wall)
    box("Banheiro_Parede_Porta", (-135, 263, 150), (50, 10, 300), wall)
    box("Banheiro_Verga", (-205, 263, 255), (90, 10, 90), wall)

    box("Mesa_Escritorio", (217, 15, 38), (80, 300, 76), prop)
    box("Cama", (-18, 445, 25), (170, 210, 50), prop)
    box("Criado_Mudo", (110, 505, 30), (50, 60, 60), prop)
    box("Sofa_Assento", (-6, -75, 22), (162, 65, 44), prop)
    box("Sofa_Encosto", (-6, -46, 45), (162, 18, 90), prop)
    box("TV_Rack", (-7, -234, 25), (90, 40, 50), prop)
    box("TV_Tela", (-7, -234, 78), (90, 8, 55), wall)
    box("Balcao_Cozinha", (-107, -405, 50), (355, 80, 100), prop)
    for z in (140, 190):
        box("Bar_Prateleira", (-107, -537, z), (250, 25, 6), prop)

    for x, y in ((0, -300), (0, 200), (-200, 404)):
        light = spawn(unreal.PointLight, (x, y, 260), label="Luz")
        configure(light.point_light_component, light_color=light_color, intensity=intensity, attenuation_radius=900.0)
    sign = spawn(unreal.TextRenderActor, (0, 548, 220), -90, "Rotulo_Epoca")
    configure(sign.text_render, text=title, world_size=50.0,
              horizontal_alignment=unreal.HorizTextAligment.EHTA_CENTER)

def make_maps(fuse, note, code):
    levels = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
    window = make_window_material()
    special = make_material("MI_Teste_Interativo", (0.9, 0.55, 0.05, 1))

    def level(name):
        if not levels.new_level("%s/Maps/%s" % (ROOT, name), False):
            raise RuntimeError("Falha ao criar o mapa " + name)

    level("L_Cyberpunk")
    room("CYBERPUNK", unreal.Color(r=90, g=120, b=255, a=255), 8000.0,
         make_material("MI_Teste_CyberParede", (0.08, 0.09, 0.2, 1)),
         make_material("MI_Teste_CyberObjeto", (0.35, 0.05, 0.3, 1)),
         make_material("MI_Teste_CyberJanela", (0.25, 0.02, 0.45, 1), window))
    interactive(unreal.DocumentPickup, "Teste_Nota", "Slice.Note", (110, 505, 62), (20, 30, 3), -90,
                special, document=note, granted_facts=tags("Period.Devastation"))
    interactive(unreal.PuzzleInteractable, "Teste_Painel", "Slice.Panel", (-277, 60, 150), (15, 60, 60), 0,
                special, prompt="Examinar painel", required_item=fuse, solved_fact=tag("Puzzle.Teste.Painel"),
                fail_message="Falta um fusível.", success_message="O painel ligou. Algo destravou no cofre.")
    safe(special)
    door(special)
    levels.save_current_level()

    level("L_Devastation")
    room("DEVASTAÇÃO", unreal.Color(r=255, g=110, b=50, a=255), 5000.0,
         make_material("MI_Teste_DevastParede", (0.12, 0.08, 0.07, 1)),
         make_material("MI_Teste_DevastObjeto", (0.25, 0.1, 0.05, 1)),
         make_material("MI_Teste_DevastJanela", (0.5, 0.12, 0.02, 1), window))
    interactive(unreal.ItemPickup, "Teste_Fusivel", "Slice.Fuse", (200, 100, 86), (15, 15, 20), 180,
                special, item=fuse, success_message="Você pegou o fusível.",
                granted_facts=tags("Period.Recovery"))
    safe(special)
    door(special)
    levels.save_current_level()

    level("L_Recovery")
    room("RECUPERAÇÃO", unreal.Color(r=255, g=240, b=190, a=255), 10000.0,
         make_material("MI_Teste_RecupParede", (0.3, 0.4, 0.25, 1)),
         make_material("MI_Teste_RecupObjeto", (0.08, 0.3, 0.08, 1)),
         make_material("MI_Teste_RecupJanela", (0.35, 0.65, 0.9, 1), window))
    code_note(code, special)
    safe(special)
    door(special)
    levels.save_current_level()

    level("L_Hotel_Persistent")
    spawn(unreal.PlayerStart, (-200, -230, 100), 30, "PlayerStart")
    floor = box("Piso_Seguranca", (0, 0, -12), (800, 1300, 20), special)
    floor.set_actor_hidden_in_game(True)
    world = unreal.get_editor_subsystem(unreal.UnrealEditorSubsystem).get_editor_world()
    for name in ("L_Cyberpunk", "L_Devastation", "L_Recovery"):
        streaming = unreal.EditorLevelUtils.add_level_to_world(
            world, "%s/Maps/%s" % (ROOT, name), unreal.LevelStreamingDynamic)
        configure(streaming, initially_loaded=True, initially_visible=False)
    levels.set_current_level_by_name("L_Hotel_Persistent")
    levels.save_all_dirty_levels()


def main():
    if EAL.does_asset_exist(ROOT + "/Maps/L_Hotel_Persistent") or EAL.does_asset_exist(ROOT + "/Maps/L_Cyberpunk"):
        raise RuntimeError("Os mapas ja existem em /Game/Jam/Maps; nada foi alterado.")
    fuse, note, code = make_data()
    make_blueprints(*make_input())
    make_maps(fuse, note, code)
    EAL.save_directory(ROOT, only_if_is_dirty=False, recursive=True)
    print("JAM SLICE OK")


if __name__ == "__main__":
    main()
