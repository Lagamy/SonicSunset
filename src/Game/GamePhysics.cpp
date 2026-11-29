#include "CollisionSystem.h"
#include "Globals.h"
#include <algorithm>

/*
The part of the physics that is the game's. The engine's switches the characters use were taken from the originals too:
- PhysicsBody::snapWhileRising: observed (recording sadx_3 0.8 to 0.82 s, the original at a ramp's lip), SADX Sonic is put down on the floor in the same tick while his velocity still points up the ramp. Shadow's script sets it to keep his probe as it was.
- PhysicsBody::moveByMeanVelocity: Shadow the Hedgehog moves so (observed, tools/live_jumpdash_stick.csv 0.727 to 0.943 s: every height step of the jump equals (old vy + new vy) / 120 within 0.0005, the new vy alone is 0.02 to 0.05 short). Whether SADX does
  the same is unknown, so Sonic keeps it off. The straight-down press of that move (PhysicsSystem::update): Shadow's player presses along the floor's normal from GROUND_GRAVITY_FAST, which undone straight up left him 11.34 * sqrt(1 - ny^2) a second uphill,
  which the original does not do (observed, live_slopes, scratchpad pressdrift.py: the sum of those displacements, 4.3 at 2.0 s and 8.1 at 3.5 s, points the way the remaining path drift does; hypothesis that it is the cause; not run).
- PhysicsBody::floorCancelledVelocity: observed (live_slopes 1.40 to 1.52 s), a start vy of 0 every other tick on a 30 degree slope made the port's move 11 % short horizontally on those ticks (the ray snap pulled it back up the slope).
- PhysicsBody::contactByFace: SADX Sonic's rule (decompile, FUN_8043d5a0 as called by FUN_804d8ccc). Shadow keeps the closest-point rule.
*/
namespace Physics
{
/*
The constants of the game's ground probe, external, read from main.dol next to FUN_8009728c: the ray is RangeFactor x radius long (plus the move), a hit nearer than NearFactor x radius is accepted at once, a farther one
needs a second ray (from HalfFactor of the way to the hit, backwards along the move for at least a radius) that finds a floor, and the body is moved to Backoff before the hit (10 x 0.1: DAT_805f1e30 x DAT_805f2a18).
*/
constexpr float GroundRayRangeFactor = 2.37f;
constexpr float GroundRayNearFactor = 2.0f;
constexpr float GroundRayHalfFactor = 0.5f;
constexpr float GroundRayBackoff = 1.0f;

/*
The game's ground probe, external, FUN_8009728c of the Shadow the Hedgehog decompile, the part after its first sweep (the collision system's move stands for that sweep): it runs only if the body was on the floor the tick before (the game's flag 2) and
the move did not end on one, and not on a rising body unless PhysicsBody::snapWhileRising (the stepped snap's rule: a jump must be able to leave the floor; Shadow's script sets it). snapDistance only switches it on (> 0). N is the previous floor's normal (the game's +0x1c8; up if there was none). A ray from the body's center along -N, GroundRayRangeFactor x radius plus the length of the intended move long, finds the
nearest triangle at distance d (none: no ground; castRay is the game's FUN_800979e8). d up to GroundRayNearFactor x radius is accepted; a farther one needs a second ray from the point HalfFactor x (d + radius) down along -N, backwards along the move (the game's
last sweep displacement, the intended move here; at least a radius long), whose nearest hit has a normal within minNormalY of N. If accepted, the body moves along -N towards the hit but stops Backoff before it, or where its sphere
touches the surface (a sphere of the radius meets a plane when it is radius / cos(angle) from it, my computation: the game sweeps the sphere along that vector with its own collision), and is on the floor if the surface it touches has
a normal within minNormalY of N, which becomes the floor's normal. Hypotheses: the move's last sweep displacement is the whole intended move; contact is the ray's triangle.
*/
void gameSnapToGround(GroundSnap& rSnap_)
{
	PhysicsBody& rBody = Globals::Physics::bodies[rSnap_.bodyId];
	if(rBody.snapDistance <= 0.0f || !rSnap_.wasGrounded || rBody.grounded || (rBody.velocity.y > 0.0f && !rBody.snapWhileRising)) return;

	float radius = rBody.snapRadius > 0.0f ? rBody.snapRadius : rSnap_.shapeRadius;
	glm::vec3 center = rSnap_.position + rSnap_.shapeCenter;
	glm::vec3 down = -rSnap_.previousNormal;
	float distance;
	glm::vec3 normal;
	PoolId areaId;
	float move = glm::length(rSnap_.move);
	if(!castRay(center, down, GroundRayRangeFactor * radius + move, rSnap_.moverBehavior, distance, normal, areaId)) return;

	bool accepted = distance <= GroundRayNearFactor * radius;
	if(!accepted && move > 1e-6f)
	{
		glm::vec3 back = -rSnap_.move / move * std::max(move, radius);
		glm::vec3 secondStart = center + down * (GroundRayHalfFactor * (distance + radius));
		float secondDistance;
		glm::vec3 secondNormal;
		PoolId secondArea;
		float backLength = glm::length(back);
		if(castRay(secondStart, back / backLength, backLength, rSnap_.moverBehavior, secondDistance, secondNormal, secondArea) && secondDistance > 0.0f)
		{
			accepted = glm::dot(secondNormal, rSnap_.previousNormal) > rBody.snapMinNormalY;
		}
	}
	float facing = glm::dot(normal, -down);
	if(!accepted || facing <= 1e-4f || glm::dot(normal, rSnap_.previousNormal) < rBody.snapMinNormalY) return;
	float travel = std::max(0.0f, std::min(distance - GroundRayBackoff, distance - rSnap_.shapeRadius / facing));

	/* snapBlockedByWall (decode in STH2005_COLLISION.md): the snap move is tried first, and not made if a wall stops it. */
	if(rBody.snapBlockedByWall && rSnap_.stoppedBeforeFloor(down, travel)) return;
	rSnap_.position += down * travel;
	rBody.grounded = true;
	rBody.groundNormal = normal;
	rBody.groundSurface = areaId;
}
}
