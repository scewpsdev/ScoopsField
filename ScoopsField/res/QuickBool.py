bl_info = {
    "name": "Quick Boolean Difference",
    "blender": (3, 0, 0),
    "category": "Object",
}

import bpy


class OBJECT_OT_quick_boolean_difference(bpy.types.Operator):
    """Subtract active cutter from selected main object"""
    bl_idname = "object.quick_boolean_difference"
    bl_label = "Quick Boolean Difference"

    @classmethod
    def poll(cls, context):
        return (
            context.mode == 'OBJECT'
            and context.active_object is not None
            and len(context.selected_objects) == 2
        )

    def execute(self, context):
        cutter = context.active_object
        main = next(
            obj for obj in context.selected_objects
            if obj != cutter
        )

        mod = main.modifiers.new(
            name="Boolean Difference",
            type='BOOLEAN'
        )
        mod.operation = 'DIFFERENCE'
        mod.solver = 'EXACT'
        mod.object = cutter

        # Hide cutter in viewport
        cutter.hide_set(True)

        # Make main object active
        bpy.ops.object.select_all(action='DESELECT')
        main.select_set(True)
        context.view_layer.objects.active = main

        return {'FINISHED'}


addon_keymaps = []


def register():
    bpy.utils.register_class(OBJECT_OT_quick_boolean_difference)

    wm = bpy.context.window_manager
    kc = wm.keyconfigs.addon
    if kc:
        km = kc.keymaps.new(name='Object Mode', space_type='EMPTY')
        kmi = km.keymap_items.new(
            OBJECT_OT_quick_boolean_difference.bl_idname,
            type='B',
            value='PRESS',
            ctrl=True,
            shift=True
        )
        addon_keymaps.append((km, kmi))


def unregister():
    for km, kmi in addon_keymaps:
        km.keymap_items.remove(kmi)
    addon_keymaps.clear()
    bpy.utils.unregister_class(OBJECT_OT_quick_boolean_difference)


if __name__ == "__main__":
    register()