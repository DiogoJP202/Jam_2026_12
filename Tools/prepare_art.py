"""No editor, selecione texturas de cor T_* em Jam/Art e execute este script."""
import unreal

BASE = "/Game/Jam/Materials/M_JamArt"
assets = unreal.EditorAssetLibrary
materials = unreal.MaterialEditingLibrary


def prepare(textures):
    parent = unreal.load_asset(BASE)
    if not parent:
        raise RuntimeError("Material ausente: " + BASE)

    for texture in textures:
        if not isinstance(texture, unreal.Texture2D):
            continue
        folder, name = texture.get_path_name().split(".")[0].rsplit("/", 1)
        if not folder.startswith("/Game/Jam/Art/") or not name.startswith("T_"):
            continue
        if not texture.get_editor_property("srgb"):
            unreal.log_warning("Ignorada textura linear: " + name)
            continue

        instance_name = "MI_" + name[2:]
        path = folder + "/" + instance_name
        if assets.does_asset_exist(path):
            instance = unreal.load_asset(path)
            if not isinstance(instance, unreal.MaterialInstanceConstant) or instance.get_editor_property("parent") != parent:
                unreal.log_warning("Material de outro tipo preservado: " + path)
                continue
        else:
            tools = unreal.AssetToolsHelpers.get_asset_tools()
            instance = tools.create_asset(instance_name, folder, unreal.MaterialInstanceConstant,
                                          unreal.MaterialInstanceConstantFactoryNew())
            if not instance:
                raise RuntimeError("Falha ao criar " + path)
            materials.set_material_instance_parent(instance, parent)

        texture.set_editor_property("filter", unreal.TextureFilter.TF_NEAREST)
        # A UE 5.7.4 retorna False mesmo ao gravar. Confira o valor efetivo.
        materials.set_material_instance_texture_parameter_value(instance, "Cor", texture)
        if materials.get_material_instance_texture_parameter_value(instance, "Cor") != texture:
            raise RuntimeError("Falha ao definir Cor em " + path)
        for obj in (texture, instance):
            if not assets.save_loaded_asset(obj, False):
                raise RuntimeError("Falha ao salvar " + obj.get_path_name())
        unreal.log("Material preparado: " + path)


if __name__ == "__main__":
    prepare(unreal.EditorUtilityLibrary.get_selected_assets())
