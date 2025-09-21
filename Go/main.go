package main

func main() {
	for {
		program := getUserChoice(MenuModeStartMenu)
		clearConsole()

		produceProgram(program)

		if program == ProgramExitProgram {
			clearConsole()
			return
		}
	}
}
