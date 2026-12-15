-- Spin Multi v2 by Necrym59
-- DESCRIPTION: Applies randomized rotation to all entities matching a specific name.
-- DESCRIPTION: [OBJECT_NAME$=""]
-- DESCRIPTION: [MIN_SPEED=10(0,500)]
-- DESCRIPTION: [MAX_SPEED=50(0,500)]
-- DESCRIPTION: [X_AXIS!=0]
-- DESCRIPTION: [Y_AXIS!=1]
-- DESCRIPTION: [Z_AXIS!=0]
-- DESCRIPTION: [@DIRECTION=1(1=Clockwise, 2=Anti-Clockwise, 3=Randomised)]

local spin_objects = {}
local object_name = {}
local min_speed = {}
local max_speed = {}
local x_axis = {}
local y_axis = {}
local z_axis = {}
local direction = {}

local status = {}

function spin_multi_properties(e, object_name, min_speed, max_speed, x_axis, y_axis, z_axis, direction)
    spin_objects[e] = {
        object_name = object_name or "rotate_item",
        min_speed = min_speed or 10,
		max_speed = max_speed or 10,		
		x_axis = x_axis or 0,
		y_axis = y_axis or 1,
		z_axis = x_axis or 0,
		direction = direction or 1,
        entities = {}
    }
end

function spin_multi_init(e)
    if not spin_objects[e] then
		spin_multi_properties(e)
    end
	status[e] = "init"
end

function spin_multi_main(e)
	local data = spin_objects[e]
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
                    local rand_speed = data.min_speed + math.random() * (data.max_speed - data.min_speed)
					if spin_objects[e].direction == 1 then rand_speed = rand_speed end
					if spin_objects[e].direction == 2 then rand_speed = rand_speed * -1 end
					if spin_objects[e].direction == 3 then
						local dircheck = math.random(0,1)
						if dircheck == 0 then rand_speed = rand_speed end
						if dircheck == 1 then rand_speed = rand_speed * -1 end
					end	
					table.insert(data.entities, {
                        id      = id,
                        base_x  = g_Entity[id]['x'],
                        base_y  = g_Entity[id]['y'],
                        base_z  = g_Entity[id]['z'],
                        speed	= rand_speed
                    })
                end
            end
        end
        status[e] = "endinit"
    end

	local time_sec = GetTimer(e) / 10000
	for _, obj in ipairs(data.entities) do		
		if g_Entity[obj.id] ~= nil then
			CollisionOff(obj.id)
			SetPosition(obj.id, obj.base_x, obj.base_y, obj.base_z)
			if spin_objects[e].x_axis == 1 then RotateX(obj.id,(time_sec * obj.speed)) end
			if spin_objects[e].y_axis == 1 then RotateY(obj.id,(time_sec * obj.speed)) end
			if spin_objects[e].z_axis == 1 then RotateZ(obj.id,(time_sec * obj.speed)) end
            if GetPlayerDistance(obj.id) < 500 then CollisionOn(obj.id) end
		end
	end
end