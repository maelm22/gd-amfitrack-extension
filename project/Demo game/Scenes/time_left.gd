extends RichTextLabel

var countdown_time

func _physics_process(_delta: float) -> void:
	countdown_time = int($"..".time_left)
	text = "Time left: "
	text += (str(countdown_time))
