"""Cria o conteudo de teste da vertical slice em /Game/Jam (greybox, input, dados, Blueprints).

Ja foi executado; serve de referencia. Recusa rodar se os mapas existirem, para nao apagar arte.
"""
import unreal

EAL = unreal.EditorAssetLibrary
TOOLS = unreal.AssetToolsHelpers.get_asset_tools()
ROOT = "/Game/Jam"
CUBE = "/Engine/BasicShapes/Cube"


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

def make_data():
    def data(path, cls):
        return create(path, cls, configure(unreal.DataAssetFactory(), data_asset_class=cls))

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
    return fuse, note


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

    player_class, player = blueprint("BP_JamPlayerController", unreal.JamPlayerController)
    configure(player, mapping_contexts=[
        unreal.load_asset("/Game/Input/IMC_Default"), unreal.load_asset("/Game/Input/IMC_MouseLook"), context],
        player_camera_manager_class=EAL.load_blueprint_class(template + "BP_FirstPersonCameraManager"), **actions)

    _, mode = blueprint("BP_JamGameMode", unreal.GameModeBase)
    configure(mode, default_pawn_class=pawn_class, player_controller_class=player_class)


# --- Mapas

def make_material(name, color):
    material = create(ROOT + "/Materials/" + name, unreal.MaterialInstanceConstant,
                      unreal.MaterialInstanceConstantFactoryNew())
    lib = unreal.MaterialEditingLibrary
    lib.set_material_instance_parent(material, unreal.load_asset("/Engine/BasicShapes/BasicShapeMaterial"))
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


def door(label, slice_tag, y, target, material):
    interactive(unreal.TimeDoor, label, slice_tag, (-388, y, 105), (20, 100, 210), 0, material,
                target_period=target)


def room(title, light_color, intensity, wall, prop):
    """Quarto de 8 x 6 x 3 m, igual nas tres epocas."""
    box("Piso", (0, 0, -10), (800, 600, 20), prop)
    box("Teto", (0, 0, 310), (800, 600, 20), wall)
    box("Parede_Porta", (-410, 0, 150), (20, 600, 300), wall)
    box("Parede_Cofre", (410, 0, 150), (20, 600, 300), wall)
    box("Parede_Painel", (0, 310, 150), (800, 20, 300), wall)
    box("Parede_Janela", (0, -310, 150), (800, 20, 300), wall)
    box("Cama", (0, -220, 25), (200, 140, 50), prop)
    box("Sofa", (-150, 250, 30), (160, 80, 60), prop)
    box("Mesa", (350, 130, 40), (80, 160, 80), prop)
    box("Movel_Cofre", (370, -150, 40), (60, 100, 80), prop)
    for x in (-200, 200):
        light = spawn(unreal.PointLight, (x, 0, 250), label="Luz")
        configure(light.point_light_component, light_color=light_color, intensity=intensity, attenuation_radius=900.0)
    sign = spawn(unreal.TextRenderActor, (0, -298, 220), 90, "Rotulo_Epoca")
    configure(sign.text_render, text=title, world_size=50.0,
              horizontal_alignment=unreal.HorizTextAligment.EHTA_CENTER)


def make_maps(fuse, note):
    levels = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
    period = unreal.JamPeriod
    special = make_material("MI_Teste_Interativo", (0.9, 0.55, 0.05, 1))

    def level(name):
        if not levels.new_level("%s/Maps/%s" % (ROOT, name), False):
            raise RuntimeError("Falha ao criar o mapa " + name)

    level("L_Cyberpunk")
    room("CYBERPUNK", unreal.Color(r=90, g=120, b=255, a=255), 8000.0,
         make_material("MI_Teste_CyberParede", (0.08, 0.09, 0.2, 1)),
         make_material("MI_Teste_CyberObjeto", (0.35, 0.05, 0.3, 1)))
    interactive(unreal.DocumentPickup, "Teste_Nota", "Slice.Note", (340, 130, 82), (20, 30, 3), 180,
                special, document=note, granted_facts=tags("Period.Devastation"))
    interactive(unreal.PuzzleInteractable, "Teste_Painel", "Slice.Panel", (100, 292, 150), (15, 60, 60), -90,
                special, prompt="Examinar painel", required_item=fuse, solved_fact=tag("Puzzle.Teste.Painel"),
                fail_message="Falta um fusível.", success_message="O painel ligou. Algo destravou no cofre.")
    safe = interactive(unreal.SafeInteractable, "Teste_Cofre", "Slice.Safe", (370, -150, 110), (60, 60, 60), 180,
                       special, success_message="O cofre se abriu.",
                       fail_message="Sem energia. O cofre continua trancado.")
    condition = unreal.JamCondition()
    condition.set_editor_property("required_facts", tags("Puzzle.Teste.Painel"))
    safe.set_editor_property("condition", condition)
    hinge, lid = safe.get_editor_property("hinge"), safe.get_editor_property("door_mesh")
    hinge.set_relative_location(unreal.Vector(50, -50, 0), False, False)
    dress(lid, make_material("MI_Teste_Tampa", (0.5, 0.5, 0.5, 1)))
    lid.set_relative_location(unreal.Vector(5, 50, 0), False, False)
    lid.set_relative_scale3d(unreal.Vector(0.1, 1, 1))
    door("Porta_Devastacao", "Slice.DoorToDevastation", -150, period.DEVASTATION, special)
    door("Porta_Recuperacao", "Slice.DoorToRecovery", 150, period.RECOVERY, special)
    levels.save_current_level()

    level("L_Devastation")
    room("DEVASTAÇÃO", unreal.Color(r=255, g=110, b=50, a=255), 5000.0,
         make_material("MI_Teste_DevastParede", (0.12, 0.08, 0.07, 1)),
         make_material("MI_Teste_DevastObjeto", (0.25, 0.1, 0.05, 1)))
    interactive(unreal.ItemPickup, "Teste_Fusivel", "Slice.Fuse", (340, 130, 90), (15, 15, 20), 180,
                special, item=fuse, success_message="Você pegou o fusível.",
                granted_facts=tags("Period.Recovery"))
    door("Porta_Volta", "Slice.DoorBackFromDevastation", -150, period.CYBERPUNK, special)
    levels.save_current_level()

    level("L_Recovery")
    room("RECUPERAÇÃO", unreal.Color(r=255, g=240, b=190, a=255), 10000.0,
         make_material("MI_Teste_RecupParede", (0.3, 0.4, 0.25, 1)),
         make_material("MI_Teste_RecupObjeto", (0.08, 0.3, 0.08, 1)))
    door("Porta_Volta", "Slice.DoorBackFromRecovery", 150, period.CYBERPUNK, special)
    levels.save_current_level()

    level("L_Hotel_Persistent")
    spawn(unreal.PlayerStart, (-150, 0, 100), label="PlayerStart")
    floor = box("Piso_Seguranca", (0, 0, -12), (1200, 1000, 20), special)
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
    fuse, note = make_data()
    make_blueprints(*make_input())
    make_maps(fuse, note)
    EAL.save_directory(ROOT, only_if_is_dirty=False, recursive=True)
    print("JAM SLICE OK")


main()
