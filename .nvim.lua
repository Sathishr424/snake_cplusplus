vim.keymap.set("n", "<leader>r", function()
	vim.cmd("w")
	vim.cmd("!cmake --build build && ./build/snake")
end, { desc = "Build & Run (CMake)" })
