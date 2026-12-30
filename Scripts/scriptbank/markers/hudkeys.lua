-- Hud Keys v3   by Necrym59
-- DESCRIPTION: When player enters this zone will Disable the Hud Keys until leaving the zone. Zone can be destroyed upon exiting.
-- DESCRIPTION: [ACTIVE_TEXT$="Hud keys active"]
-- DESCRIPTION: [INACTIVE_TEXT$="Hud keys inactive"]
-- DESCRIPTION: [ZONEHEIGHT=100(0,1000)]
-- DESCRIPTION: [!SPAWN_AT_START=1] if unchecked use a switch or other trigger to spawn this zone
-- DESCRIPTION: [!DESTROY_ON_EXIT=0] if checked will destroy zone upon exiting

local hudkeys				= {}
local active_text 			= {}
local inactive_text 		= {}
local zoneheight			= {}
local destroy_on_exit		= {}
local spawn_at_start		= {}
	
local status				= {}
local doonce				= {}
	
function hudkeys_properties(e, active_text, inactive_text, zoneheight, spawn_at_start, destroy_on_exit)
	hudkeys[e].active_text = active_text
	hudkeys[e].inactive_text = inactive_text	
	hudkeys[e].zoneheight = zoneheight or 100
	hudkeys[e].spawn_at_start = spawn_at_start
	hudkeys[e].destroy_on_exit = destroy_on_exit
end 

function hudkeys_init(e)
	hudkeys[e] = {}
	hudkeys[e].active_text = "Hud keys active"
	hudkeys[e].inactive_text = "Hud keys inactive"
	hudkeys[e].zoneheight = 100
	hudkeys[e].spawn_at_start = 1
	hudkeys[e].destroy_on_exit = 0	
	status[e] = "init"
	doonce[e] = 0
end

function hudkeys_main(e)
	if status[e] == "init" then
		if hudkeys[e].spawn_at_start == 1 then SetActivated(e,1) end
		if hudkeys[e].spawn_at_start == 0 then SetActivated(e,0) end
		status[e] = "endinit"
	end
	
	if g_Entity[e]['activated'] == 1 then
		if g_Entity[e]['plrinzone']== 1 and g_PlayerHealth > 0 and g_PlayerPosY < g_Entity[e]['y']+hudkeys[e].zoneheight then
			if doonce[e] == 0 then
				DisableBoundHudKeys()
				Prompt(hudkeys[e].inactive_text)
				doonce[e] = 1
			end	
		end
		if g_Entity[e]['plrinzone']== 0 then
			if doonce[e] == 1 then
				EnableBoundHudKeys()
				Prompt(hudkeys[e].active_text)				
				doonce[e] = 0
				if hudkeys[e].destroy_on_exit == 1 then Destroy(e) end
			end
		end
	end
end
