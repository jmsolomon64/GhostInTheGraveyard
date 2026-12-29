gameObj := ./Components/GameObject.cpp
collider := ./Components/Collider.cpp
obstacle := ./Components/Obstacle.cpp

GameObject:
	g++ -DGameObjTest -o GameObject $(gameObj) -lSDL3
	./GameObject

Collider:
	g++ -DColliderTest -o Collider $(collider) -lSDL3
	./Collider

Obstacle:
	g++ -DObstacleTest -o Obstacle $(obstacle) $(gameObj) $(collider) -lSDL3 
	./Obstacle

clean:
	rm -f ./GameObject
	rm -f ./Collider
	rm -f ./Obstacle