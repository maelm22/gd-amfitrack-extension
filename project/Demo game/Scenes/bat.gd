extends CharacterBody3D

var points

signal get_point

func _ready() -> void:
	pass
	


func _on_area_3d_body_entered(body: Node3D) -> void:
	if body.is_in_group("balls"):
		get_point.emit()
	pass
