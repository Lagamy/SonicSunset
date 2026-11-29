	/*
	The fields of Physics::PhysicsBody that are the game's (PhysicsBody.h includes this file inside the struct): the settings of Shadow's ground probe (Game/GamePhysics.cpp; snapByGame switches it on, sf.setGroundSnapMode sets them). snapRadius is the sphere radius the
	game's record holds (+0x274: 5.0 for Shadow in a RAM dump; 0 = the shape's own radius). snapMinNormalY: how close to the previous floor's normal a surface has to be to count as floor (cos 80 degrees = 0.1736, external: the compare constant DAT_805f2a10;
	it is the dot with that normal, not a y). snapBlockedByWall (hypothesis, the game's snap move, see docs/ai/STH2005_COLLISION.md; not verified): if the move of the snap is stopped by a wall or ceiling before it reaches a floor, the body is not on the floor after
	the move (grounded stays false), so the gameplay's air branch runs. Set by the gameplay (Shadow's player).
	*/
	float snapRadius = 0.0f;
	float snapMinNormalY = 0.1736f;
	bool snapBlockedByWall = false;
