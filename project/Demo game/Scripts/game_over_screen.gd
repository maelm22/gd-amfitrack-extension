extends Control

signal get_points

func _on_countdown_timeout() -> void:
	get_tree().paused = true
	get_points.emit()
	show()

func _on_restart_pressed() -> void:
	get_tree().reload_current_scene()
	hide()


func _on_pointcounter_send_points(points: Variant) -> void:
		$your_points.text += str(points)
