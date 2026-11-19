extends Node

signal pause

func _physics_process(_delta: float) -> void:
	if Input.is_action_just_pressed("pause"):
		pause.emit()
	pass
