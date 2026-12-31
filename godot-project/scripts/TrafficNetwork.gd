@tool
extends Node2D

@export var simulation: TrafficSim_GD
@export_tool_button("Bake / Register Scene") var bake_btn = initSim

func _ready() -> void:
	# Optional: Still run automatically on Play, or remove if only baking in editor
	if not Engine.is_editor_hint() and simulation != null:
		initSim()

func initSim() -> void:
	if simulation == null:
		push_warning("Simulation node is not assigned!")
		return
		
	simulation.registerSceneToSimulation_2D()
	
	# If registerSceneToSimulation_2D modifies scene properties/nodes, mark dirty to save:
	if Engine.is_editor_hint():
		EditorInterface.mark_scene_as_unsaved()
