-- Startup of the game (main.cpp runs it once the discs are open and the shaders exist, after main.lua): which level is loaded and which players stand in it, and the L key that switches to the next level while running.
-- START is the level at startup. Each level has a camera start and a start position per player (observed or placeholders, as they were in main.cpp).
local START = "EmeraldCoast"
-- true = the app starts with the HubWorld loaded (HubWorld.json, as File > Load HubWorld: its first level is active, or none when the file is empty); false = START alone.
local START_AS_HUB = true

local ORDER = {"EmeraldCoast", "Stg0100"}
local LEVELS = {
	EmeraldCoast = {
		game = "sadx",
		camera = {-12.0, 30.0, 142.0},
		players = {sonic = {0, 10, 5}, shadow = {0, 4, -5}},
	},
	-- The camera starts at the middle of the largest sector of the first section of stg0100 (observed in its world, with the 90 degree yaw of ONEInstance.h applied); the real start of the stage is not known.
	Stg0100 = {
		game = "sth2005",
		camera = {-3440, -4860, 0},
		players = {sonic = {-3430, -4542 + 5.3, 5}, shadow = {-3430, -4541.5, -5}},
	},
}
-- A level without a start of its own (a file of Levels/ loaded from the editor) gets this one: placeholders.
local DEFAULT_START = {camera = {0.0, 30.0, 100.0}, players = {sonic = {0, 10, 5}, shadow = {0, 4, -5}}}
local CHARACTERS = {"sonic", "shadow"}

local current = START
local level = sf.none
local players = {}

-- An empty HubWorld (File > Load HubWorld with no levels in HubWorld.json) has no level: there is nothing to unload.
local function unloadCurrent()
	if level ~= sf.none then sf.unloadLevel(level) end
end

-- Experimental: the ground snap also depends on the game the loaded level belongs to. A character in a level of its own game keeps the snap its script sets. In a level of the other game the behaviour GroundSnap is given to it (once, on
-- the level load that needs it) and applies that game's snap mode after the character's own behaviour every tick (sf.setGroundSnapMode: a field left out keeps the character's value). Hypothesis, not observed: the other game's
-- character in a level uses the snap of the level's game. A level with no `game` (a file of Levels/ loaded from the editor) changes nothing.
local CHARACTER_GAME = {SASonic = "sadx", Shadow = "sth2005"}
local SNAP_OF_GAME = {
	-- The stepped probe straight down (PhysicsBody::snapDistance) of SADX Sonic, without his rising rule.
	sadx = {ray = false, blockedByWall = false, whileRising = false},
	-- The game's ray probe along the last floor's normal, as Shadow's: radius 0 = the body's own shape, accepts within 80 degrees of the normal (docs/ai/STH2005_COLLISION.md).
	sth2005 = {ray = true, radius = 0.0, minNormalY = math.cos(math.rad(80)), blockedByWall = true, whileRising = false},
}
-- What the character's script sets itself (attachShadowPlayer; Sonic: the engine's defaults, his rising rule is set by his script each tick). Written once when a level of the character's own game loads, because the foreign mode above stays in the body
-- after GroundSnap stops applying it.
local NATIVE_SNAP = {
	SASonic = {ray = false, radius = 0.0, minNormalY = math.cos(math.rad(80)), blockedByWall = false},
	Shadow = {ray = true, radius = 5.0, minNormalY = math.cos(math.rad(80)), blockedByWall = true, whileRising = true},
}
local snapGiven = {}
local snapMode = {}

sf.functions(sf.behavior("GroundSnap"), {onUpdate = function(entity)
	local mode = snapMode[entity]
	if mode ~= nil then sf.setGroundSnapMode(entity, mode) end
end})

-- Called on every level load for one player: attaches GroundSnap on demand and sets which mode it applies (nil = the character's own).
local function setLevelSnap(entity, levelGame)
	local own = CHARACTER_GAME[sf.name(entity)]
	local foreign = levelGame ~= nil and own ~= nil and levelGame ~= own
	snapMode[entity] = foreign and SNAP_OF_GAME[levelGame] or nil
	if not foreign and NATIVE_SNAP[sf.name(entity)] ~= nil then sf.setGroundSnapMode(entity, NATIVE_SNAP[sf.name(entity)]) end
	if foreign and not snapGiven[entity] then
		snapGiven[entity] = true
		sf.give(entity, "GroundSnap")
	end
end

-- Loads the level (alone, or with the whole HubWorld.json when hub is true) and puts the camera and the players at its start. A hub load with no name enters at the first level of HubWorld.json.
local hubMode = false
local function enter(name, hub)
	hubMode = hub == true
	if hub then
		level = sf.loadHubWorld(name)
		if level ~= sf.none then name = sf.levelName(level) end
	else
		level = sf.loadLevel(name)
	end
	local data = LEVELS[name] or DEFAULT_START
	current = name
	sf.setCamera(table.unpack(data.camera))
	for i, character in ipairs(CHARACTERS) do
		local start = data.players[character]
		if players[i] == nil then
			players[i] = sf.spawnPlayer(character, table.unpack(start))
			attachPlayer(players[i])
		else
			sf.setPosition(players[i], table.unpack(start))
			sf.setVelocity(players[i], 0, 0, 0)
		end
	end
	for _, player in ipairs(players) do setLevelSnap(player, data.game) end
	recordPlayerStarts()
end

-- L unloads the level and loads the next one of ORDER. The old level goes at the start of the next tick (sf.unloadLevel), so the new one is loaded on the tick after the key.
-- A LoadLevel / LoadHubWorld trigger (main.lua) asks for the same thing through `pending` = {name, hub}: the level goes, then that one is loaded.
local lHeld = false
local unloading = false
local pending = nil
sf.functions(sf.behavior("LevelSwitch"), {onUpdate = function(entity)
	if unloading then
		if level ~= sf.none and sf.levelExists(level) then return end
		unloading = false
		if pending ~= nil then
			local request = pending
			pending = nil
			enter(request.name, request.hub)
			return
		end
		local index = 1
		for i, name in ipairs(ORDER) do
			if name == current then index = i % #ORDER + 1 end
		end
		enter(ORDER[index])
		return
	end
	if pending ~= nil then
		unloadCurrent()
		unloading = true
		return
	end
	local lPressed = not sf.debugMode() and sf.key("L")
	local switch = lPressed and not lHeld
	lHeld = lPressed
	if switch then
		unloadCurrent()
		unloading = true
	end
end})

-- What the LoadLevel / LoadHubWorld triggers of main.lua call: the level goes at the next tick, then that one is loaded (name nil: the first entry of HubWorld.json). Ignored while a change is under way.
function requestLevelLoad(name, hub)
	if pending ~= nil or unloading then return end
	pending = {name = name, hub = hub}
end

-- The engine's reset (the editor's Stop and File > Load level / Load HubWorld, Scripting::resetGame): first call, the level is asked to go; second call, it is gone, so the same level (or the one named, a file of Levels/) is loaded with its objects and the players at its start. mode is "level" or "hub" (File > Load HubWorld); nil keeps the kind of the last load.
function resetGame(unloaded, name, mode)
	if not unloaded then
		unloadCurrent()
		return
	end
	unloading = false
	pending = nil
	lHeld = false
	if mode == "hub" then
		enter(name, true)
	elseif mode == "level" then
		enter(name or current, false)
	else
		enter(name or current, hubMode)
	end
	resetPlayers()
end

if START_AS_HUB then enter(nil, true) else enter(START) end
sf.give(players[1], "LevelSwitch")
