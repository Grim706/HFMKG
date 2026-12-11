extends CharacterBody2D

var SPEED = 1500
var vel : float


func _physics_process(delta: float):
	
	move_local_x(vel * SPEED * delta)
