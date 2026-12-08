local is_windows = vim.fn.has("win32") == 1

local function project_root()
	local source = debug.getinfo(1, "S").source:sub(2)
	return vim.fs.root(vim.fs.dirname(source), { ".nvim", ".git", "CMakeLists.txt" }) or vim.uv.cwd()
end

local root = project_root()

local function script(name, ...)
	local path = root .. "/scripts/" .. name .. (is_windows and ".bat" or ".sh")
	local cmd = is_windows and { "cmd.exe", "/d", "/c", path } or { "bash", path }
	return vim.list_extend(cmd, { ... })
end

local function active_day()
	local file = io.open(root .. "/CMakeLists.txt", "r")
	if not file then
		return nil
	end
	local text = file:read("*a")
	file:close()
	return text:match('set%s*%(%s*DAY%s*"([^"]+)"')
end

local function text_strategy()
	return { "jobstart", use_terminal = false }
end

local function build_components()
	return {
		"on_exit_set_status",
		{ "on_complete_notify", on_change = true },
		{ "open_output", on_start = "never", on_complete = "failure", direction = "horizontal" },
		{ "on_complete_dispose", timeout = 300 },
	}
end

local function run_components(config)
	return {
		"on_exit_set_status",
		{ "on_complete_notify", on_change = true },
		{ "open_output", on_start = "always", on_complete = "never", direction = "horizontal", focus = true },
		{ "close_key" },
		{ "dependencies", tasks = { "Build " .. config }, sequential = true },
	}
end

local function configure()
	return {
		name = "Configure",
		cmd = script("configure"),
		cwd = root,
		strategy = text_strategy(),
		components = build_components(),
	}
end

local function build(config)
	return {
		name = "Build " .. config,
		cmd = script("build", config),
		cwd = root,
		strategy = text_strategy(),
		components = build_components(),
	}
end

local function run(config)
	return function()
		local day = active_day()
		if not day then
			vim.notify("No set(DAY ...) in " .. root .. "/CMakeLists.txt", vim.log.levels.ERROR)
			day = "?"
		end
		return {
			name = "Run " .. config .. " day" .. day,
			cmd = script("run", "day" .. day, config),
			cwd = root,
			strategy = text_strategy(),
			components = run_components(config),
		}
	end
end

return {
	generator = function()
		return {
			{ name = "Configure", builder = configure },
			{
				name = "Build Debug",
				builder = function()
					return build("Debug")
				end,
			},
			{
				name = "Build Release",
				builder = function()
					return build("Release")
				end,
			},
			{ name = "Run Debug", builder = run("Debug") },
			{ name = "Run Release", builder = run("Release") },
		}
	end,
}
