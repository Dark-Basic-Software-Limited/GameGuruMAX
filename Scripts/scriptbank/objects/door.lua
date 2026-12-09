-- Door v34 by Lee and Necrym59 and Hailee
-- DESCRIPTION: Open and closes an 'animating' door when the player is within [Range=70(50,500)],
-- DESCRIPTION: and when triggered will open the door, play <Sound0> and turn collision off after a delay of [DELAY=1000].
-- DESCRIPTION: When the door is closed, play <Sound1> is played. You can elect to keep the door [Unlocked!=1], and customize the [LockedText$="Door locked. Find key"].
-- DESCRIPTION: Select if the door also [CannotClose!=0], and customize the [ToOpenText$="to open door"] and [ToCloseText$="to close door"]
-- DESCRIPTION: Select if the door can [AutoClose!=0] after a [AutoCloseDelay=5000]
-- DESCRIPTION: [!USE_SWITCH=0]
-- DESCRIPTION: [SWITCH_TEXT$="Door is operated by a switch"]
-- DESCRIPTION: [@SOUND_SYNC=1(1=Hinged Door,2=Sliding Door)] 
-- DESCRIPTION: [@OPEN_ANIMATION$=-1(0=AnimSetList)]
-- DESCRIPTION: [@CLOSE_ANIMATION$=-1(0=AnimSetList)]
-- DESCRIPTION: [@PROMPT_DISPLAY=2(1=Local,2=Screen)]
-- DESCRIPTION: [@ITEM_HIGHLIGHT=0(0=None,1=Shape,2=Outline,3=Icon)]
-- DESCRIPTION: [HIGHLIGHT_ICON_IMAGEFILE$="imagebank\\icons\\hand.png"]

local module_misclib = require "scriptbank\\module_misclib"
local U = require "scriptbank\\utillib"
local NAVMESH = require "scriptbank\\navmeshlib"
g_tEnt = {}

local door				= {}
local range				= {}
local delay				= {}
local unlocked			= {}
local lockedtext		= {}
local cannotclose		= {}
local toopentext 		= {}
local toclosetext 		= {}
local autoclose 		= {}
local autoclosedelay 	= {}
local use_switch 		= {}
local switch_text 		= {}
local sound_sync		= {}
local open_animation	= {}
local close_animation	= {}
local prompt_display	= {}
local item_highlight 	= {}
local highlight_icon	= {}

local door_pressed 		= {}
local autodelay			= {}
local tEnt 				= {}
local selectobj 		= {}
local status			= {}
local hl_icon			= {}
local hl_imgwidth		= {}
local hl_imgheight		= {}

function door_properties(e, range, delay, unlocked, lockedtext, cannotclose, toopentext, toclosetext, autoclose, autoclosedelay, use_switch, switch_text, sound_sync, open_animation, close_animation, prompt_display, item_highlight, highlight_icon_imagefile)
	-- A level stores these values by POSITION, and v32/v33 inserted new ones ahead of prompt_display, so a door saved
	-- by an older door.lua arrives shifted. Its icon path gives it away - the only non-numeric string, landing where
	-- v33 has dropdown numbers: v30/v31 (14 values) in close_animation, v32 (15 values) in prompt_display.
	if type(close_animation) == "string" and tonumber(close_animation) == nil then
		prompt_display, item_highlight, highlight_icon_imagefile = sound_sync, open_animation, close_animation
		sound_sync, open_animation, close_animation = nil, nil, nil
	elseif type(prompt_display) == "string" and tonumber(prompt_display) == nil then
		prompt_display, item_highlight, highlight_icon_imagefile = open_animation, close_animation, prompt_display
		open_animation, close_animation = nil, nil
	end
	door[e]['range'] = range
	door[e]['delay'] = delay
	door[e]['unlocked'] = unlocked
	door[e]['lockedtext'] = lockedtext
	door[e]['cannotclose'] = cannotclose
	door[e]['toopentext'] = toopentext
	door[e]['toclosetext'] = toclosetext
	door[e]['autoclose'] = autoclose
	door[e]['autoclosedelay'] = autoclosedelay or 0
	door[e]['use_switch'] = use_switch or 0
	door[e]['switch_text'] = switch_text
	door[e]['sound_sync'] = sound_sync or 1
	-- an animation slot not chosen (left at -1, or missing from a level saved before v33) keeps the named open/close
	-- anims: "=-1" / "=nil" resolve to the model's WHOLE animation, so the door would open and shut in one go
	if (tonumber(open_animation) or 0) > 0 then door[e]['open_animation'] = "=" .. tostring(open_animation) else door[e]['open_animation'] = "open" end
	if (tonumber(close_animation) or 0) > 0 then door[e]['close_animation'] = "=" .. tostring(close_animation) else door[e]['close_animation'] = "close" end
	door[e]['prompt_display'] = prompt_display or 2	
	door[e]['item_highlight'] = item_highlight or 0
	door[e]['highlight_icon'] = highlight_icon_imagefile
end

function door_init(e)
	door[e] = {}
	door[e]['range'] = 70
	door[e]['delay'] = 1000
	door[e]['unlocked'] = 1
	door[e]['lockedtext'] = "Door locked. Find key"
	door[e]['cannotclose'] = 0
	door[e]['toopentext'] = "to open door"
	door[e]['toclosetext'] = "to close door"	
	door[e]['autoclose'] = 0
	door[e]['autoclosedelay'] = 5000
	door[e]['use_switch'] = 0
	door[e]['switch_text'] = "Door is operated by a switch"
	door[e]['sound_sync'] = 1
	door[e]['open_animation'] = "open"	
	door[e]['close_animation'] = "close"	
	door[e]['prompt_display'] = 2
	door[e]['item_highlight'] = 0
	door[e]['highlight_icon'] = "imagebank\\icons\\hand.png"

	
	door[e]['mode'] = 0
	door[e]['blocking'] = 1
	door[e]['originalx'] = -1
	door[e]['originaly'] = -1
	door[e]['originalz'] = -1
	
	status[e] = "init"
	hl_icon[e] = 0
	hl_imgwidth[e] = 0
	hl_imgheight[e] = 0
	door_pressed[e] = 0
	g_tEnt = 0
	tEnt[e] = 0
	autodelay[e] = math.huge
	selectobj[e] = 0
	door[e]['alwaysactive'] = GetEntityAlwaysActive(e) -- the editor's Always Active choice (see the end of door_main)
	door[e]['awake'] = 1
	SetEntityAlwaysActive(e,1)
end

function door_main(e)
	
	if status[e] == "init" then
		if door[e]['item_highlight'] == 3 and door[e]['highlight_icon'] ~= "" then
			hl_icon[e] = CreateSprite(LoadImage(door[e]['highlight_icon']))
			hl_imgwidth[e] = GetImageWidth(LoadImage(door[e]['highlight_icon']))
			hl_imgheight[e] = GetImageHeight(LoadImage(door[e]['highlight_icon']))
			SetSpriteSize(hl_icon[e],-1,-1)
			SetSpriteDepth(hl_icon[e],100)
			SetSpriteOffset(hl_icon[e],hl_imgwidth[e]/2.0, hl_imgheight[e]/2.0)
			SetSpritePosition(hl_icon[e],500,500)
		end
		status[e] = "endinit"
	end

	if door[e]['range'] == nil then door[e]['range'] = 70 end
	if door[e]['delay'] == nil then door[e]['delay'] = 1000 end
	if door[e]['unlocked'] == nil then door[e]['unlocked'] = 1 end
	if door[e]['lockedtext'] == nil then door[e]['lockedtext'] = "Door locked. Find key" end
	if door[e]['toopentext'] == nil then door[e]['toopentext'] = "to open door" end
	if door[e]['toclosetext'] == nil then door[e]['toclosetext'] = "to close door" end	
	
	if door[e]['originalx'] == -1 then
		door[e]['originalx'] = g_Entity[e]['x']
		door[e]['originaly'] = g_Entity[e]['y']
		door[e]['originalz'] = g_Entity[e]['z']
		return
	end
	
	local PlayerDist = GetPlayerDistance(e)

	local nRange = door[e]['range']
	if nRange == nil then nRange = 100 end
	
	if door[e]['unlocked'] == 1 then
		door[e]['unlocked'] = 0
		SetEntityHasKey(e,1)
		g_Entity[e]['haskey'] = 1
	else
		-- if was spawned at start, and it was locked, and then activated, this means we want to unlock the door
		if GetEntitySpawnAtStart(e) ~= 0 and g_Entity[e]['activated'] == 1 then
			SetEntityHasKey(e,1)
			g_Entity[e]['haskey'] = 1
		end
	end
	
	if door[e]['use_switch'] == 0 then
		local LookingAt = GetPlrLookingAtEx(e,1)

		if PlayerDist < nRange and GetEntityVisibility(e) == 1 and LookingAt == 1 then
			--pinpoint select object--
			module_misclib.pinpoint(e,nRange,door[e]['item_highlight'],hl_icon[e])
			tEnt[e] = g_tEnt
			--end pinpoint select object--	
			if PlayerDist < nRange and GetEntityVisibility(e) == 1 and tEnt[e] == e then
				if g_Entity[e]['haskey'] ~= 1 then
					if door[e]['prompt_display'] == 1 then TextCenterOnX(50,55,1,door[e]['lockedtext']) end
					if door[e]['prompt_display'] == 2 then Prompt(door[e]['lockedtext']) end					
				else
					if door[e]['mode'] == 0 then
						if 1 then
							if GetGamePlayerStateXBOX() == 1 then
								if door[e]['prompt_display'] == 1 then TextCenterOnX(50,55,1,"Press Y button " .. door[e]['toopentext']) end
								if door[e]['prompt_display'] == 2 then Prompt("Press Y button " .. door[e]['toopentext']) end
							else
								if GetHeadTracker() == 1 then
									if door[e]['prompt_display'] == 1 then TextCenterOnX(50,55,1,"Trigger to " .. door[e]['toopentext']) end
									if door[e]['prompt_display'] == 2 then Prompt("Trigger to " .. door[e]['toopentext']) end							
								else
									if door[e]['prompt_display'] == 1 then TextCenterOnX(50,55,1,"Press E to " .. door[e]['toopentext']) end
									if door[e]['prompt_display'] == 2 then Prompt("Press E to " .. door[e]['toopentext']) end								
								end
							end
							if g_KeyPressE == 1 and g_Entity[e]['animating'] == 0 and door_pressed[e] == 0 then
								door[e]['mode'] = 201
								door_pressed[e] = 1
								autodelay[e] = g_Time + door[e]['autoclosedelay']
							end
						end
					else
						if door[e]['mode'] == 1 then
							if door[e]['cannotclose'] == 0 then
								if GetGamePlayerStateXBOX() == 1 then
									if door[e]['prompt_display'] == 1 then TextCenterOnX(50,55,1,"Press Y button " .. door[e]['toclosetext']) end
									if door[e]['prompt_display'] == 2 then Prompt("Press Y button " .. door[e]['toclosetext']) end
								else
									if GetHeadTracker() == 1 then
										if door[e]['prompt_display'] == 1 then TextCenterOnX(50,55,1,"Trigger to " .. door[e]['toclosetext']) end
										if door[e]['prompt_display'] == 2 then Prompt("Trigger to " .. door[e]['toclosetext']) end							
									else
										if door[e]['prompt_display'] == 1 then TextCenterOnX(50,55,1,"Press E to " .. door[e]['toclosetext']) end
										if door[e]['prompt_display'] == 2 then Prompt("Press E to " .. door[e]['toclosetext']) end								
									end
								end
								if g_KeyPressE == 1 and g_Entity[e]['animating'] == 0 and door_pressed[e] == 0 then
									door[e]['mode'] = 202
									door_pressed[e] = 1
								end
							end
						end						
					end				
				end
			end
		end
	end	
	if door[e]['use_switch'] == 1 then
		local LookingAt = GetPlrLookingAtEx(e,1)
		if PlayerDist < nRange and GetEntityVisibility(e) == 1 and LookingAt == 1 then
			if door[e]['prompt_display'] == 1 then TextCenterOnX(50,55,1,door[e]['switch_text']) end
			if door[e]['prompt_display'] == 2 then Prompt(door[e]['switch_text']) end
		end
	end

	if door[e]['use_switch'] == 1 and g_Entity[e]['haskey'] == 1 then
		if g_Entity[e]['activated'] == 1 and door_pressed[e] == 0 then
			if door[e]['mode'] == 0 then
				door[e]['mode'] = 201
				door_pressed[e] = 1
				autodelay[e] = g_Time + door[e]['autoclosedelay']
				SetActivated(e,0)
			end
		end	
	end	
	
	if door[e]['autoclose'] == 1 and door[e]['cannotclose'] == 0 and g_Entity[e]['animating'] == 0 then
		if g_Time > autodelay[e] then
			door[e]['mode'] = 202
			door_pressed[e] = 1
			autodelay[e] = math.huge
		end
	end	
	if door[e]['mode'] == 201 then
		-- open door trigger
		SetAnimationName(e,door[e]['open_animation'])
		PlayAnimation(e)
		door[e]['mode'] = 2
		PlaySound(e,0)
		PerformLogicConnections(e)
		StartTimer(e)
	end
	if door[e]['mode'] == 2 then
		-- door collision after X second
		if GetTimer(e)>door[e]['delay'] then
			CollisionOff(e)
			door[e]['mode'] = 1
			door[e]['blocking'] = 2
		end		
	end
	if door[e]['mode'] == 202 then
		-- close door trigger
		SetAnimationName(e,door[e]['close_animation'])
		PlayAnimation(e)
		if door[e]['sound_sync'] == 2 then PlaySound(e,1) end
		door[e]['mode'] = 3
		StartTimer(e)
	end
	if door[e]['mode'] == 3 then
		-- door collision after X second		
		if GetTimer(e)>door[e]['delay'] then
			CollisionOn(e)
			if door[e]['sound_sync'] == 1 then PlaySound(e,1) end
			PerformLogicConnections(e)
			door[e]['mode'] = 0
			door[e]['blocking'] = 1	
			SetActivated(e,0)
		end		
	end
	if g_KeyPressE == 0 then
		door_pressed[e] = 0
	end
	
	-- navmesh blocker system
	door[e]['blocking'] = NAVMESH.HandleBlocker(e,door[e]['blocking'],door[e]['originalx'],door[e]['originaly'],door[e]['originalz'])

	-- restore logic
	if g_EntityExtra[e]['restoremenow'] ~= nil then
		if g_EntityExtra[e]['restoremenow'] == 1 then
			g_EntityExtra[e]['restoremenow'] = 0
			if door[e]['mode'] == 0 then
				door.blocking = 1
			end
		end
	end

	-- logic cost: the engine pauses an object's logic while the player is over 750 units away unless it is Always Active.
	-- A closed, idle, unlocked press-E door that has placed its navmesh blocker can be paused (it can only be used up
	-- close), so it goes back to the editor's Always Active choice. A switch-operated or locked door (a remote unlock must
	-- be heard), or one opening, open, closing, still animating or with an auto-close pending, keeps running.
	local doorawake = 1
	if door[e]['use_switch'] == 0 and door[e]['mode'] == 0 and door[e]['blocking'] == 0 and g_Entity[e]['haskey'] == 1
	and g_Entity[e]['animating'] == 0 and (door[e]['autoclose'] ~= 1 or autodelay[e] == math.huge) then
		doorawake = door[e]['alwaysactive'] or 0
	end
	if door[e]['awake'] ~= doorawake then
		door[e]['awake'] = doorawake
		SetEntityAlwaysActive(e,doorawake)
	end
end