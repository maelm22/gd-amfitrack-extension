extends CharacterBody3D

var points

func _ready() -> void:
	points = 0
	


func _on_area_3d_body_entered(body: Node3D) -> void:
	if body.name == "ball":
		points += 1
	print_debug(points)
