gameOut := ./Game
gameObjOut := ./GameObject
gameObj := ./Components/GameObject.cpp
colliderOut := ./Collider
collider := ./Components/Collider.cpp
obstacleOut := ./Obstacle
obstacle := ./Components/Obstacle.cpp
level := ./Services/Level.cpp
room := ./Services/Room.cpp
controller := ./Input/Controller.cpp
sdl3 := -lSDL3 -lSDL3_image

GameObject:
	g++ -DGameObjTest -o $(gameObjOut) $(gameObj) $(sdl3)
	$(gameObjOut)

Collider:
	g++ -DColliderTest -o $(colliderOut) $(collider) $(sdl3)
	$(colliderOut)

Obstacle:
	g++ -DObstacleTest -o $(obstacleOut) $(obstacle) $(gameObj) $(collider) $(sdl3) 
	$(obstacleOut)

Game:
	g++ -o $(gameOut) main.cpp $(controller) $(room) $(level) $(obstacle) $(gameObj) $(collider) $(sdl3)
	$(gameOut)

clean:
	rm -f $(gameObjOut)
	rm -f $(colliderOut)
	rm -f $(obstacleOut)
	rm -f $(gameOut)