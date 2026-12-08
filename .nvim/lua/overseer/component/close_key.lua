return {
	desc = "Map q and <C-c> to close the task output window",
	params = {},
	constructor = function()
		return {
			on_start = function(_, task)
				local buffer = task:get_bufnr()
				if not buffer then
					return
				end
				local function close()
					if task:is_running() then
						task:stop()
					end
					pcall(vim.cmd.close)
				end
				vim.keymap.set("n", "q", close, { buffer = buffer, desc = "Close task output" })
				vim.keymap.set("n", "<C-c>", close, { buffer = buffer, desc = "Close task output" })
			end,
		}
	end,
}
