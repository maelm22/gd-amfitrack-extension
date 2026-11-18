extends RichTextLabel
var points

func _ready() -> void:
	points = 0
	text = "Points: "
	append_text(str(points))

func _on_bat_get_point() -> void:
	points +=1
	append_text(str(points))
