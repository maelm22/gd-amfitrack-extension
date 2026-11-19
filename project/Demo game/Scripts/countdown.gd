extends Timer

var initial_time

func _ready() -> void:
	initial_time = 5
	wait_time = initial_time
	start()
