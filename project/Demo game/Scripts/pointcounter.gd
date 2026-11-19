extends RichTextLabel
var points

signal send_points(points)
var bat

func _ready() -> void:
	bat = $"../AmfiTrackOrigin/AmfiTrackNode/bat"
	bat.get_point.connect(update_points)
	points = 0
	text = "Points: "
	append_text(str(points))

func update_points() -> void:
	points += 1
	text = "Points: "
	text += (str(points))
	


func _on_game_over_screen_get_points() -> void:
	send_points.emit(points)
