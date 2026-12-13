-- Hover Multi v2 by Necrym59
-- DESCRIPTION: Applies randomized hovering to all entities matching a specific name.
-- DESCRIPTION: [OBJECT_NAME$=""]
-- DESCRIPTION: [MIN_HEIGHT=5(0,500)]
-- DESCRIPTION: [MAX_HEIGHT=20(0,500)]
-- DESCRIPTION: [#MIN_SPEED=1.5(0.1,5.0)]
-- DESCRIPTION: [#MAX_SPEED=4.0(0.1,10.0)]

local hover_objects = {}
local object_name = {}
local initialized = {}
local min_height = {}
local max_height = {}
local min_speed = {}
local max_speed = {}

local status = {}

function hover_multi_properties(e, object_name, min_height, max_height, min_speed, max_speed)
    hover_objects[e] = {
        object_name = object_name or "hover_item",
        min_height  = min_height or 5,
        max_height  = max_height or 20,
        min_speed   = min_speed or 1.5,
        max_speed   = max_speed or 4.0,
        entities    = {}
    }
end

function hover_multi_init(e)
    if not hover_objects[e] then
        hover_multi_properties(e)
    end
	status[e] = "init"
end

function hover_multi_main(e)
    local data = hover_objects[e]
    if not data then return end

    if status[e] == "init" then
        math.randomseed(os.time() + e)
        local target = string.lower(data.object_name)

        for id = 1, g_EntityElementMax do
            if g_Entity[id] ~= nil then
                local ent_name = GetEntityName(id)
                if ent_name ~= nil and string.lower(ent_name) == target then
                    GravityOff(id)
                    CollisionOff(id)
                    local rand_height = data.min_height + math.random() * (data.max_height - data.min_height)
                    local rand_speed  = data.min_speed + math.random() * (data.max_speed - data.min_speed)
                    local rand_phase  = math.random() * (math.pi * 2)
					table.insert(data.entities, {
                        id      = id,
                        base_x  = g_Entity[id]['x'],
                        base_y  = g_Entity[id]['y'],
                        base_z  = g_Entity[id]['z'],
                        height  = rand_height,
                        speed   = rand_speed,
                        phase   = rand_phase
                    })
                end
            end
        end
        status[e] = "endinit"
    end

	local time_sec = GetTimer(e) / 1000
	for _, obj in ipairs(data.entities) do
		if g_Entity[obj.id] ~= nil then
			CollisionOff(obj.id)
			local offset_y = math.sin((time_sec * obj.speed) + obj.phase) * obj.height
			SetPosition(obj.id, obj.base_x, obj.base_y + offset_y, obj.base_z)
            if GetPlayerDistance(obj.id) < 500 then CollisionOn(obj.id) end
		end
	end
end