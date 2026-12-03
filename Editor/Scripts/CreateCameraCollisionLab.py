# Run inside O3DE Editor with the Python Editor Bindings Gem enabled.
# Creates a disposable PhysX collision test room; it does not create school art assets.

import azlmbr.bus as bus
import azlmbr.editor as editor
import azlmbr.entity as entity
import azlmbr.components as components
import azlmbr.math as math
import azlmbr.legacy.general as general

LEVEL_NAME = "CameraCollisionLab"

# The editor must be running with this project and its PhysX Gem enabled.
general.create_level_no_prompt(LEVEL_NAME, 32, 1.0, False)

component_type_ids = editor.EditorComponentAPIBus(
    bus.Broadcast,
    "FindComponentTypeIds",
    ["PhysX Static Rigid Body", "PhysX Collider"]
)

if len(component_type_ids) != 2:
    raise RuntimeError(
        "This O3DE installation did not expose both PhysX Static Rigid Body and PhysX Collider."
    )

def add_static_box(name, x, y, z, uniform_scale=1.0):
    entity_id = editor.ToolsApplicationRequestBus(
        bus.Broadcast, "CreateNewEntity", entity.EntityId()
    )

    if not entity_id.IsValid():
        raise RuntimeError("Could not create entity: " + name)

    editor.EditorEntityAPIBus(bus.Event, "SetName", entity_id, name)
    components.TransformBus(
        bus.Event, "SetLocalTranslation", entity_id, math.Vector3(x, y, z)
    )
    components.TransformBus(
        bus.Event, "SetLocalUniformScale", entity_id, uniform_scale
    )

    added = editor.EditorComponentAPIBus(
        bus.Broadcast, "AddComponentsOfType", entity_id, component_type_ids
    )
    if not added.IsSuccess():
        raise RuntimeError("Could not add PhysX components to: " + name)

    component_ids = added.GetValue()
    collider_component_id = component_ids[1]

    # Draw Collider is an editor visualization aid. If the property label differs
    # in a later O3DE build, the physical components are still created.
    try:
        editor.EditorComponentAPIBus(
            bus.Broadcast, "SetComponentProperty",
            collider_component_id, "Draw Collider", True
        )
    except:
        print("Enable Draw Collider manually for: " + name)

    return entity_id

# Floor tiles: a real static PhysX surface under the test room.
for x in range(-5, 6):
    for y in range(-5, 6):
        add_static_box("Floor_{0}_{1}".format(x, y), x, y, -0.5, 1.0)

# Back wall with a centered doorway (two side posts and a lintel).
for z in range(0, 3):
    for x in range(-5, 6):
        if x in (-1, 0, 1) and z < 2:
            continue
        add_static_box("BackWall_{0}_{1}".format(x, z), x, 5, z + 0.5, 1.0)

# Left and right walls close the room.
for z in range(0, 3):
    for y in range(-4, 5):
        add_static_box("LeftWall_{0}_{1}".format(y, z), -5, y, z + 0.5, 1.0)
        add_static_box("RightWall_{0}_{1}".format(y, z), 5, y, z + 0.5, 1.0)

# A freestanding L-shaped corner tests camera rotation around an obstruction.
for z in range(0, 3):
    for x in range(1, 5):
        add_static_box("Corner_X_{0}_{1}".format(x, z), x, -1, z + 0.5, 1.0)
    for y in range(-4, 0):
        add_static_box("Corner_Y_{0}_{1}".format(y, z), 1, y, z + 0.5, 1.0)

# A narrow doorway frame in the inner test wall.
for z in range(0, 3):
    for x in (2, 4):
        add_static_box("DoorPost_{0}_{1}".format(x, z), x, 2, z + 0.5, 1.0)
for x in (2, 3, 4):
    add_static_box("DoorLintel_{0}".format(x), x, 2, 2.5, 1.0)

general.save_level()
print("CameraCollisionLab created. Add the player and active camera entities, then run the rotation tests.")
