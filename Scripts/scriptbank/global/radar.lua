-- Radar v10 by Necrym59 and Hailee
-- DESCRIPTION: A global behavior that adds a Radar to your game. Set Entity IsObjective or use the Radar Objective behavior to add other markers.
-- DESCRIPTION: [RADAR_SIZE=20(5,80)]
-- DESCRIPTION: [RADAR_RANGE=4000(1000,5000)]
-- DESCRIPTION: [RADAR_SCREEN_X=85(0,100)]
-- DESCRIPTION: [RADAR_SCREEN_Y=20(0,100)]
-- DESCRIPTION: [@RADAR_BLIPS=1(1=Standard, 2=Detailed)] Detailed swaps the standard blip images for the detailed ones
-- DESCRIPTION: [@RADAR_STYLE=1(1=Rotating, 2=Fixed)]
-- DESCRIPTION: [RADAR_IMAGEFILE$="imagebank\\misc\\testimages\\radar\\radar1.png"]
-- DESCRIPTION: [RED_BLIP_IMAGEFILE$="imagebank\\misc\\testimages\\radar\\radar-red.png"]
-- DESCRIPTION: [GREEN_BLIP_IMAGEFILE$="imagebank\\misc\\testimages\\radar\\radar-green.png"]
-- DESCRIPTION: [YELLOW_BLIP_IMAGEFILE$="imagebank\\misc\\testimages\\radar\\radar-yellow.png"]
-- DESCRIPTION: [BLUE_BLIP_IMAGEFILE$="imagebank\\misc\\testimages\\radar\\radar-blue.png"]
-- DESCRIPTION: [WHITE_BLIP_IMAGEFILE$="imagebank\\misc\\testimages\\radar\\radar-white.png"]
-- DESCRIPTION: [PURPLE_BLIP_IMAGEFILE$="imagebank\\misc\\testimages\\radar\\radar-purple.png"]
-- DESCRIPTION: [ORANGE_BLIP_IMAGEFILE$="imagebank\\misc\\testimages\\radar\\radar-orange.png"]
-- DESCRIPTION: [#BLIP_SIZE=0.5(0.1,1.0)] Blip size on radar display
-- DESCRIPTION: [BLIP_FALLOFF=15(1,50)] Blip falloff point on radar display
-- DESCRIPTION: [@DISPLAY_MODE=1(1=Always On, 2=Selected Weapon)]
-- DESCRIPTION: [@SELECTED_WEAPON$=-1(0=AnyWeaponList)] Specific Weapon to use 

local  U = require "scriptbank\\utillib"

g_LegacyNPC = {}
local lower = string.lower
local atan  = math.atan2
local sin   = math.sin
local cos   = math.cos
local sqrt  = math.sqrt
local rad   = math.rad

local gEnt = g_Entity
local radar 			= {}
local screenx     		= {}
local screeny     		= {}
local size  			= {}
local range 			= {}
local blips 			= {}
local style 			= {}
local radar_image 		= {}
local red_blip_image	= {}
local green_blip_image	= {}
local yellow_blip_image	= {}
local blue_blip_image	= {}
local white_blip_image	= {}
local purple_blip_image	= {}
local orange_blip_image	= {}
local blip_size			= {}
local blip_falloff		= {}
local display_mode		= {}
local selected_weapon	= {}

local status  		= {}
local radarSprite	= {}
local hideSprites	= {}
local radarRngCorrect = {}
local radarMakeInvisible = 0
local radarShowing = 0
local radarVideoHide = 0
local radarImages = {}
local radSprites = {}
local timer = 0
g_character_attack = g_character_attack or {}
g_zombie_attack    = g_zombie_attack    or {}
g_base_ratio = 16 / 9
g_aspect_ratio = ( GetDeviceWidth() / GetDeviceHeight() )
g_aspectXcorrect = 1
g_aspectYcorrect = 1
g_imageRef = 0

function radar_hideallsprites()
	radarVideoHide = 1
end

function radar_showallsprites()
	radarVideoHide = 0
end

function radar_properties(e, radar_size, radar_range, radar_screen_X, radar_screen_Y, radar_blips, radar_style, radar_imagefile, red_blip_imagefile, green_blip_imagefile, yellow_blip_imagefile, blue_blip_imagefile, white_blip_imagefile, purple_blip_imagefile, orange_blip_imagefile, blip_size, blip_falloff, display_mode, selected_weapon)
	radar[e].size = radar_size
	radar[e].range = radar_range
	radar[e].screenx = radar_screen_X
	radar[e].screeny = radar_screen_Y
	if tonumber(radar_style) == nil then
		-- settings saved by a Radar v5 to v9, which had no blips setting: every later one is a place earlier
		radar_blips, radar_style, radar_imagefile, red_blip_imagefile, green_blip_imagefile, yellow_blip_imagefile, blue_blip_imagefile, white_blip_imagefile, purple_blip_imagefile, orange_blip_imagefile, blip_size, blip_falloff, display_mode, selected_weapon = 1, radar_blips, radar_style, radar_imagefile, red_blip_imagefile, green_blip_imagefile, yellow_blip_imagefile, blue_blip_imagefile, white_blip_imagefile, purple_blip_imagefile, orange_blip_imagefile, blip_size, blip_falloff, display_mode
	end
	radar[e].blips = tonumber(radar_blips) or 1
	radar[e].style = tonumber(radar_style) or 1
	if red_blip_imagefile == nil then
		-- settings saved by a Radar before v5 end here: the others keep their defaults from init
		radar[e].radar_image = radar_imagefile or radar[e].radar_image
		return
	end
	radar[e].radar_image = radar_imagefile
	radar[e].red_blip_image = red_blip_imagefile
	radar[e].green_blip_image = green_blip_imagefile
	radar[e].yellow_blip_image = yellow_blip_imagefile
	radar[e].blue_blip_image = blue_blip_imagefile
	radar[e].white_blip_image = white_blip_imagefile
	radar[e].purple_blip_image = purple_blip_imagefile
	radar[e].orange_blip_image = orange_blip_imagefile
	radar[e].blip_size = blip_size
	radar[e].blip_falloff = blip_falloff
	radar[e].display_mode = display_mode or 1
	radar[e].selected_weapon = tostring(GetWeaponName(selected_weapon-1))
end	
function radar_init(e)
	radar[e] = {}
	radar[e].size  = 20
	radar[e].range = 4000
	radar[e].screenx = 85
	radar[e].screeny = 20
	radar[e].blips = 1
	radar[e].style = 1
	radar[e].radar_image = "imagebank\\misc\\testimages\\radar\\radar1.png"
	radar[e].red_blip_image = "imagebank\\misc\\testimages\\radar\\radar-red.png"
	radar[e].green_blip_image  = "imagebank\\misc\\testimages\\radar\\radar-green.png"
	radar[e].yellow_blip_image = "imagebank\\misc\\testimages\\radar\\radar-yellow.png"
	radar[e].blue_blip_image   = "imagebank\\misc\\testimages\\radar\\radar-blue.png"
	radar[e].white_blip_image  = "imagebank\\misc\\testimages\\radar\\radar-white.png"
	radar[e].purple_blip_image = "imagebank\\misc\\testimages\\radar\\radar-purple.png"
	radar[e].orange_blip_image = "imagebank\\misc\\testimages\\radar\\radar-orange.png"	
	radar[e].blip_size = 0.5	
	radar[e].blip_falloff = 15
	radar[e].display_mode = 1
	radar[e].selected_weapon = ""
	
	radarSprite[e] = 0
	radarRngCorrect[e] = 0
	hideSprites[e] = 0	
	status[e] = "init"
end

if g_aspect_ratio < g_base_ratio then
		g_aspectYcorrect = g_aspect_ratio / g_base_ratio
elseif
   g_aspect_ratio > g_base_ratio then
		g_aspectXcorrect = g_base_ratio / g_aspect_ratio 
end

local function isEnemy(e)
	local Ent = gEnt[e]
	local EntityAL = GetEntityAllegiance(Ent)	
	if Ent.active > 0 and Ent.health > 0 then	
		local Atk = g_character_attack[e] or g_zombie_attack[e]
		if Atk ~= nil then
			if Atk.target == 'player' or Atk.target == 'hostile' then
				return 'red'
			else				
				return 'green'
			end			
		end
		if g_LegacyNPC == 1 and EntityAL == 0 then return 'red' end
		if g_LegacyNPC == 0 and EntityAL == 0 then return 'green' end
	end
end

local function deleteTargets(entlist)
	for k, v in pairs(radSprites) do
		if v ~= nil then
			local delSprite = true
			for _, j in pairs(entlist) do
				if k == j then
					if isEnemy(k) == radSprites[k].typ or
					   ( isObjective ~= nil and isObjective(j) ~= nil ) or
					   ( v.typ == 'yellow' and GetEntityObjective(j) > 0 ) then
						delSprite = false
					end					
					break
				end
			end
			if delSprite then 
				DeleteSprite(v.spr)
				radSprites[k] = nil
			end
		end
	end
end

function radar_main(e)

	if status[e] == "init" then
		radarSprite[e] = CreateSprite(LoadImage(radar[e].radar_image))
		SetSpriteDepth(radarSprite[e],100)
		SetSpriteColor(radarSprite[e],0,0,0,0)
		SizeSpriteCentred(radarSprite[e],radar[e].size,radar[e].size * g_base_ratio)
		radarRngCorrect[e] = radar[e].range / 3000
		status[e] = "endinit"
	end
	----------

	CurrentlyHeldWeaponID = GetPlayerWeaponID()
	if radar[e].display_mode == 1 then
		radarMakeInvisible = 0
	end
	if radar[e].display_mode == 2 then
		if CurrentlyHeldWeaponID == GetWeaponID(radar[e].selected_weapon) then 
			--DISPLAY OVERLAY
			radarMakeInvisible = 0
		end
		if CurrentlyHeldWeaponID ~= GetWeaponID(radar[e].selected_weapon) then 
			--HIDE OVERLAY
			radarMakeInvisible = 1						
		end
	end		
	if radarVideoHide == 1 then radarMakeInvisible = 1 end
	----------

	if radarMakeInvisible == 0 then 
		if radarShowing == 0 then
			SetSpriteColor(radarSprite[e],255,255,255,255)
			SetSpritePosition(radarSprite[e],radar[e].screenx,radar[e].screeny)
			radarShowing = 1
		end
		if radar[e].style == 1 then
			SetSpriteAngle(radarSprite[e],-g_PlayerAngY)
		end
		hideSprites[e] = 0
	end
	if radarMakeInvisible == 1 then
		if radarShowing == 1 then		
			SetSpritePosition(radarSprite[e],1000,1000)
			SetSpriteColor(radarSprite[e],0,0,0,0)
			radarShowing = 0
		end
		hideSprites[e] = 1
	end
	
	if g_Time > timer then
		timer = g_Time + 100  			-- do 10 times per second	
		local entlist = U.ClosestEntities(radar[e].range)		
		deleteTargets(entlist)			-- delete any sprites we don't need anymore		
		for _, k in pairs(entlist) do	-- create sprites as needed
			local typ = isEnemy(k)
			local EntityAL = GetEntityAllegiance(k)
			local EntityOB = GetEntityObjective(k)		
			if typ ~= nil and radSprites[k] == nil then
				if typ == 'red' and EntityAL == 0 then radSprites[k] = makeSprite(typ,radar[e].red_blip_image,radar[e].blip_size,radar[e].blips) end
				-- Check for Allegiances --				
				if typ == 'red' and EntityAL == 1 then radSprites[k] = makeSprite(typ,radar[e].green_blip_image,radar[e].blip_size,radar[e].blips) end
				if typ == 'green' and EntityAL == 1 then radSprites[k] = makeSprite(typ,radar[e].green_blip_image,radar[e].blip_size,radar[e].blips) end
				if typ == 'green' and EntityAL == 2 then radSprites[k] = makeSprite(typ,radar[e].green_blip_image,radar[e].blip_size,radar[e].blips) end
				if typ == 'green' and g_LegacyNPC == 0 and EntityAL == 0 then radSprites[k] = makeSprite(typ,radar[e].green_blip_image,radar[e].blip_size,radar[e].blips) end
				if typ == 'green' and g_LegacyNPC == 1 and EntityAL == 0 then radSprites[k] = makeSprite(typ,radar[e].red_blip_image,radar[e].blip_size,radar[e].blips) end
			end
			if radSprites[k] == nil and
				isObjective ~= nil then				
				local typ = isObjective(k)
				if typ ~= nil then
					if typ == 'red' then radSprites[k] = makeSprite(lower(typ),radar[e].red_blip_image,radar[e].blip_size,radar[e].blips) end
					if typ == 'green' then radSprites[k] = makeSprite(lower(typ),radar[e].green_blip_image,radar[e].blip_size,radar[e].blips) end
					if typ == 'blue' then radSprites[k] = makeSprite(lower(typ),radar[e].blue_blip_image,radar[e].blip_size,radar[e].blips) end
					if typ == 'yellow' then radSprites[k] = makeSprite(lower(typ),radar[e].yellow_blip_image,radar[e].blip_size,radar[e].blips) end
					if typ == 'white' then radSprites[k] = makeSprite(lower(typ),radar[e].white_blip_image,radar[e].blip_size,radar[e].blips) end
					if typ == 'purple' then radSprites[k] = makeSprite(lower(typ),radar[e].purple_blip_image,radar[e].blip_size,radar[e].blips) end	
					if typ == 'orange' then radSprites[k] = makeSprite(lower(typ),radar[e].orange_blip_image,radar[e].blip_size,radar[e].blips) end					
				end				
			end
			if EntityOB > 0 and radSprites[k] == nil then
				typ = 'yellow'
				if typ == 'yellow' then radSprites[k] = makeSprite(lower(typ),radar[e].yellow_blip_image,radar[e].blip_size,radar[e].blips) end
			end	
		end
	end
	
	-- finally display the sprites
	for k, v in pairs(radSprites) do
		local Ent = gEnt[k] 
		if Ent ~= nil then
			local x = g_PlayerPosX - Ent.x
			local z = g_PlayerPosZ - Ent.z
			local angle = atan( z , x ) + -90 * 0.0174533 + rad( g_PlayerAngY )
			dist = sqrt( x * x + z * z  )
			if dist > 2576 * radarRngCorrect[e] then
				dist = 2576 * radarRngCorrect[e]
			end
			dist = dist / 200 / radarRngCorrect[e]
			x = radar[e].screenx + sin(angle) * (dist / g_base_ratio ) * radar[e].size / radar[e].blip_falloff * g_aspectXcorrect
			z = radar[e].screeny + cos(angle) * (dist) * radar[e].size / radar[e].blip_falloff * g_aspectYcorrect
			if hideSprites[e] == 0 then	SetSpritePosition(v.spr,x,z) end
			if hideSprites[e] == 1 then	SetSpritePosition(v.spr,200,200) end
		else
			SetSpritePosition(v.spr,200,200)
		end
	end	
end

function SizeSpriteCentred(spr,x,y,offx,offy)
	local xs, ys = x * g_aspectXcorrect, y * g_aspectYcorrect
	offx = offx or xs / 2
	offy = offy or ys / 2
	SetSpriteSize(spr,xs,ys)
	SetSpriteOffset(spr,offx,offy)
end	

local detailedImages = { red='radar-enemy_red', green='radar-enemy_green', yellow='radar-objective_yellow', blue='radar-objective_blue', white='radar-objective_white', purple='radar-objective_purple', orange='radar-objective_orange' }

function makeSprite(typ,imageRef,size,blips)
	local detailed = detailedImages[typ]
	if detailed == nil then return nil end
	if blips == 2 and lower(imageRef or ""):match("([^\\/]+)$") == "radar-"..typ..".png" then
		imageRef = "imagebank\\misc\\testimages\\radar\\"..detailed..".png"
	end
	-- each image is loaded once: a deleted sprite does not give its image back
	if radarImages[imageRef] == nil then radarImages[imageRef] = LoadImage(imageRef) end
	local sprite = CreateSprite(radarImages[imageRef])
	if sprite ~= nil then
		SetSpriteDepth(sprite,1)
		SizeSpriteCentred( sprite, size, size * g_base_ratio )
		return { spr = sprite, typ = typ }
	end
end
