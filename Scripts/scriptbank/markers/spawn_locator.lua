-- LUA Script - precede every function and global member with lowercase name of script + '_main'
-- Spawn Locator v11 by Necrym59
-- DESCRIPTION: Will relocate the player to a designated spawn marker. Place under the Player Start Marker or use as a zone.
-- DESCRIPTION: [@@SPAWN_MARKER_USER_GLOBAL$=""(0=globallist)] user global required for using spawn markers (eg: MySpawnMarkers)
-- DESCRIPTION: [SPAWN_MARKER_NAME$=""] for optional specific spawning, leave blank if assigned via other behaviors.
-- DESCRIPTION: [SPAWN_X_ADJUST=0(-500,500)] Allows adjustment of spawn locator x position
-- DESCRIPTION: [SPAWN_Y_ADJUST=0(-500,500)] Allows adjustment of spawn locator y position
-- DESCRIPTION: [SPAWN_Z_ADJUST=0(-500,500)] Allows adjustment of spawn locator z position
-- DESCRIPTION: [@MARKER_HIDDEN=1(1=No,2=Yes)] Hides the named spawn marker
-- DESCRIPTION: [@MARKER_COLLISION=1(1=Off,2=On)] Enable/Disable marker_collision on the named spawn marker
-- DESCRIPTION: [@ACTIVATION=1(1=Always On,2=Deactivate after use)] Activation/Deactivation for this zone
-- DESCRIPTION: [ZONEHEIGHT=100(0,1000)]
-- DESCRIPTION: [SpawnAtStart!=1] if unchecked use a switch or other trigger to spawn this zone

local lower = string.lower
local spawn_locator = {}
local spawn_marker_user_global = {}
local spawn_marker_name = {}
local spawn_x_adjust = {}
local spawn_y_adjust = {}
local spawn_z_adjust = {}
local marker_hidden = {}
local marker_collision = {}
local activation = {}
local zoneheight = {}
local spawnatstart = {}

local spawn_marker_number = {}
local pos_x	= {}
local pos_y	= {}
local pos_z	= {}
local ang_y	= {}
local status = {}

function spawn_locator_properties(e, spawn_marker_user_global, spawn_marker_name, spawn_x_adjust, spawn_y_adjust, spawn_z_adjust, marker_hidden, marker_collision, activation, zoneheight, spawnatstart)
	spawn_locator[e].spawn_marker_user_global = spawn_marker_user_global
	spawn_locator[e].spawn_marker_name = lower(spawn_marker_name or "")
	spawn_locator[e].spawn_x_adjust = spawn_x_adjust or 0
	spawn_locator[e].spawn_y_adjust = spawn_y_adjust or 0
	spawn_locator[e].spawn_z_adjust = spawn_z_adjust or 0
	spawn_locator[e].marker_hidden = marker_hidden or 1
	spawn_locator[e].marker_collision = marker_collision or 1
	spawn_locator[e].activation = activation or 1
	spawn_locator[e].zoneheight = zoneheight
	spawn_locator[e].spawnatstart = spawnatstart
end

function spawn_locator_init(e)
	spawn_locator[e] = {}
	spawn_locator[e].spawn_marker_user_global = ""
	spawn_locator[e].spawn_marker_name = ""
	spawn_locator[e].spawn_x_adjust = 0
	spawn_locator[e].spawn_y_adjust = 0
	spawn_locator[e].spawn_z_adjust = 0
	spawn_locator[e].marker_hidden = 1
	spawn_locator[e].marker_collision = 1
	spawn_locator[e].activation = 1
	spawn_locator[e].zoneheight = 100
	spawn_locator[e].spawnatstart = 1	

	spawn_locator[e].spawn_marker_number = 0
	status[e] = "init"
end

function spawn_locator_main(e)

	if status[e] == "init" then
		if spawn_locator[e].spawnatstart == 1 then SetActivated(e,1) end
		if spawn_locator[e].spawnatstart == 0 then SetActivated(e,0) end
		status[e] = "endinit"
	end

	-- Do not resolve or write spawn markers outside the active zone.
	if g_Entity[e]['activated'] ~= 1 then return end
	if g_Entity[e]['plrinzone'] ~= 1 then return end
	if g_PlayerPosY <= g_Entity[e]['y'] or g_PlayerPosY >= g_Entity[e]['y'] + spawn_locator[e].zoneheight then return end
	if spawn_locator[e].spawn_marker_name == "" then spawn_locator[e].spawn_marker_name = _G["g_UserGlobal['"..spawn_locator[e].spawn_marker_user_global.."']"] end
	if type(spawn_locator[e].spawn_marker_name) ~= "string" or spawn_locator[e].spawn_marker_name == "" then return end

	-- Resolve the destination before committing the global or teleporting.
	for ee = 1, g_EntityElementMax do
		if g_Entity[ee] ~= nil and lower(GetEntityName(ee)) == lower(spawn_locator[e].spawn_marker_name) then
			spawn_locator[e].spawn_marker_number = ee
			GravityOff(ee)
			if spawn_locator[e].marker_hidden == 2 then Hide(ee) end
			if spawn_locator[e].marker_collision == 2 then CollisionOn(ee) end
			if spawn_locator[e].spawn_marker_name ~= "" and _G["g_UserGlobal['"..spawn_locator[e].spawn_marker_user_global.."']"] ~= nil and _G["g_UserGlobal['"..spawn_locator[e].spawn_marker_user_global.."']"] ~= spawn_locator[e].spawn_marker_name then
				_G["g_UserGlobal['"..spawn_locator[e].spawn_marker_user_global.."']"] = spawn_locator[e].spawn_marker_name
			end
			SetFreezePosition(g_Entity[ee]['x'] + spawn_locator[e].spawn_x_adjust, g_Entity[ee]['y'] + spawn_locator[e].spawn_y_adjust + 35, g_Entity[ee]['z'] + spawn_locator[e].spawn_z_adjust)
			TransportToFreezePositionOnly()
			SetGamePlayerControlFinalCameraAngley(g_Entity[ee]['angley'])
			if spawn_locator[e].activation == 2 then SetActivated(e,0) end
			return
		end
	end
end
