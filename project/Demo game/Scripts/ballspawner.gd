extends Node3D

var ball = preload("res://Demo game/Scenes/ball.tscn")

func _ready() -> void:
	pass

func _on_spawn_timer_timeout() -> void:
	var ball_instance = ball.instantiate()
	add_child(ball_instance)
