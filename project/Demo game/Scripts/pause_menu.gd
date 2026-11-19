extends Control

signal pause

func _physics_process(_delta: float) -> void:
	if Input.is_action_just_pressed("pause"):
		pause.emit()
	pass


func _on_game_manager_pause() -> void:
	get_tree().paused = true
	show()


func _on_unpause_pressed() -> void:
	hide()
	get_tree().paused = false
