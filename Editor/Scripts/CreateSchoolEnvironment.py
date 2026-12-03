# Run inside O3DE Editor with PythonEditorBindings, WhiteBox and PhysX enabled.
# Creates a visible, collision-ready first-pass school blockout.
# This is architectural grayboxing, not final art or a complete playable level.

import azlmbr.bus as bus
import azlmbr.editor as editor
import azlmbr.entity as entity
import azlmbr.components as components
import azlmbr.math as math
import azlmbr.legacy.general as general

LEVEL_NAME = "SchoolEnvironment"
WALL_HEIGHT = 4.0
WALL_THICKNESS = 0.30
FLOOR_Z = -0.15

general.create_level_no_prompt(LEVEL_NAME, 64, 1.0, False)

component_names = [
    "White Box",
    "Box Shape",
    "PhysX Static Rigid Body",
    "PhysX Collider",
]
component_type_ids = editor.EditorComponentAPIBus(
    bus.Broadcast, "FindComponentTypeIds", component_names
)
if len(component_type_ids) != len(component_names):
    raise RuntimeError(
        "Missing required components. Enable WhiteBox and PhysX Gems, then restart the Editor."
    )

created_entities = []

def add_box(name, center, size):
    entity_id = editor.ToolsApplicationRequestBus(
        bus.Broadcast, "CreateNewEntity", entity.EntityId()
    )
    if not entity_id.IsValid():
        raise RuntimeError("Could not create entity: " + name)

    editor.EditorEntityAPIBus(bus.Event, "SetName", entity_id, name)
    components.TransformBus(
        bus.Event, "SetLocalTranslation", entity_id,
        math.Vector3(center[0], center[1], center[2])
    )
    components.TransformBus(
        bus.Event, "SetLocalScale", entity_id,
        math.Vector3(size[0], size[1], size[2])
    )

    added = editor.EditorComponentAPIBus(
        bus.Broadcast, "AddComponentsOfType", entity_id, component_type_ids
    )
    if not added.IsSuccess():
        raise RuntimeError("Could not add render/shape/PhysX components to: " + name)

    created_entities.append(entity_id)
    return entity_id

def wall_x(name, x1, x2, y, z=WALL_HEIGHT / 2.0):
    if x2 > x1:
        add_box(name, ((x1 + x2) / 2.0, y, z),
                (x2 - x1, WALL_THICKNESS, WALL_HEIGHT))

def wall_y(name, x, y1, y2, z=WALL_HEIGHT / 2.0):
    if y2 > y1:
        add_box(name, (x, (y1 + y2) / 2.0, z),
                (WALL_THICKNESS, y2 - y1, WALL_HEIGHT))

def door_lintel(name, x1, x2, y):
    add_box(name, ((x1 + x2) / 2.0, y, 3.65),
            (x2 - x1, WALL_THICKNESS, 0.70))

# Main floor slab: 36 m x 24 m.
add_box("School_Foundation_Floor", (0.0, 0.0, FLOOR_Z), (36.0, 24.0, 0.30))

# Exterior shell. The south entrance is intentionally left open.
wall_x("Exterior_North_Wall", -18.0, 18.0, 12.0)
wall_x("Exterior_South_West", -18.0, -2.0, -12.0)
wall_x("Exterior_South_East", 2.0, 18.0, -12.0)
door_lintel("Main_Entrance_Lintel", -2.0, 2.0, -12.0)
wall_y("Exterior_West_Wall", -18.0, -12.0, 12.0)
wall_y("Exterior_East_Wall", 18.0, -12.0, 12.0)

# Central corridor, running through the full building.
# Door openings connect the corridor to each room.
north_door_centers = [-13.0, -5.0, 3.0, 11.0]
south_door_centers = [-12.0, -4.0, 4.0, 12.0]

cursor = -18.0
for index, center in enumerate(north_door_centers):
    left, right = center - 1.1, center + 1.1
    wall_x("North_Corridor_Wall_{0}".format(index), cursor, left, 2.5)
    door_lintel("North_Door_Lintel_{0}".format(index), left, right, 2.5)
    cursor = right
wall_x("North_Corridor_Wall_End", cursor, 18.0, 2.5)

cursor = -18.0
for index, center in enumerate(south_door_centers):
    left, right = center - 1.1, center + 1.1
    wall_x("South_Corridor_Wall_{0}".format(index), cursor, left, -2.5)
    door_lintel("South_Door_Lintel_{0}".format(index), left, right, -2.5)
    cursor = right
wall_x("South_Corridor_Wall_End", cursor, 18.0, -2.5)

# North wing: four classrooms divided by full-height partitions.
for index, x in enumerate([-9.0, -1.0, 7.0]):
    wall_y("North_Classroom_Partition_{0}".format(index), x, 2.5, 12.0)

# South wing: classrooms, administration and a larger common room.
for index, x in enumerate([-9.0, 0.0, 9.0]):
    wall_y("South_Wing_Partition_{0}".format(index), x, -12.0, -2.5)

# A short partition creates a reception/administration area near the entrance.
wall_x("Reception_Back_Wall_Left", -18.0, -10.0, -8.0)
wall_x("Reception_Back_Wall_Right", -7.0, -2.0, -8.0)
door_lintel("Reception_Door_Header", -10.0, -7.0, -8.0)

# Structural columns in the corridor and common areas.
for x in [-16.0, -8.0, 0.0, 8.0, 16.0]:
    for y in [-2.5, 2.5]:
        add_box("Corridor_Column_{0}_{1}".format(int(x), int(y)),
                (x, y, 1.8), (0.35, 0.35, 3.6))

# Low plinths mark a central reception desk and two classroom counters.
add_box("Reception_Counter_Blockout", (-13.0, -9.0, 0.55), (3.0, 0.8, 1.1))
add_box("Library_Counter_Blockout", (12.0, 8.0, 0.55), (3.0, 0.8, 1.1))
add_box("Cafeteria_Counter_Blockout", (12.0, -8.0, 0.55), (4.0, 0.9, 1.1))

general.save_level()
print("SchoolEnvironment created with {0} entities.".format(len(created_entities)))
print("Open the level and inspect the White Box geometry and PhysX collisions.")
