package main

import (
	"bufio"
	"fmt"
	"os"
	"strconv"
)

type Program int
type MenuMode int

const (
	ProgramExitProgram Program = iota
	ProgramExpModuleProgram
	ProgramModInverse1Program
	ProgramModInverse2Program
	ProgramShamirEncryptionProgram
	ProgramDiophantineProgram
	ProgramAttackSimulationsProgram
)

const (
	MenuModeStartMenu MenuMode = iota
	MenuModeExpModuleMenu
	MenuModeModInverse1Menu
	MenuModeModInverse2Menu
	MenuModeShamirEncryptionMenu
	MenuModeDiophantineMenu
	MenuModeAttackSimulationsMenu
)

func showMenu(mode MenuMode) {
	switch mode {
	case MenuModeStartMenu:
		fmt.Println("Выберите одну из следующих программ:")
		fmt.Println("0. Выход из программы")
		fmt.Println("1. Находит значение выражения a^x mod p")
		fmt.Println("2. Находит значение d и (u, v) для выражения (c*d) mod m")
		fmt.Println("3. Находит значение c выражения c^(-1) mod m = d")
		fmt.Println("4. Шифрует строку при помощи алгоритма Шамира")
		fmt.Println("5. Решает уравнение 275a + 145b = 10, а также находит цепную дробь выражения 275 / 145")
		fmt.Println("6. Демонстрирует эмуляции атаки на алгоритм Шамира")
		fmt.Print("Выберите одну из задач: ")
	case MenuModeExpModuleMenu:
		fmt.Print("Введите a, x, p (где p - простое): ")
	case MenuModeModInverse1Menu:
		fmt.Print("Введите c и m для выражения c*d mod m = 1: ")
	case MenuModeModInverse2Menu:
		fmt.Print("Введите c и m для выражения c^(-1) mod m = d: ")
	case MenuModeShamirEncryptionMenu:
		fmt.Print("Введите путь до шифруемого файла: ")
	case MenuModeDiophantineMenu:
		// Без вывода
	case MenuModeAttackSimulationsMenu:
		fmt.Println("Симуляция атаки MitM на алгоритм Шамира:")
		fmt.Print("Введите путь до файла для атаки: ")
	default:
		fmt.Print(">>> Error: something wrong (showUserMenu function)")
	}
}

func getUserChoice(choice MenuMode) Program {
	inputError := "Ошибка. Введите число от 0 до 6"

	for {
		showMenu(choice)
		reader := bufio.NewReader(os.Stdin)
		input, _ := reader.ReadString('\n')
		input = input[:len(input)-1] // Remove newline

		userChoice, err := strconv.Atoi(input)
		if err != nil || userChoice < 0 || userChoice > 6 {
			userInputError(inputError)
			continue
		}

		return Program(userChoice)
	}
}

func produceProgram(program Program) {
	switch program {
	case ProgramExpModuleProgram:
		showMenu(MenuModeExpModuleMenu)
		expModule()
	case ProgramModInverse1Program:
		showMenu(MenuModeModInverse1Menu)
		modInverse1()
	case ProgramModInverse2Program:
		showMenu(MenuModeModInverse2Menu)
		modInverse2()
	case ProgramShamirEncryptionProgram:
		showMenu(MenuModeShamirEncryptionMenu)
		shamir()
	case ProgramDiophantineProgram:
		solveDiophant()
	case ProgramAttackSimulationsProgram:
		showMenu(MenuModeAttackSimulationsMenu)
		mitmAttackFile()
	default:
		fmt.Println(">>> Something wrong (executeTask function)")
	}
}

func userInputError(errorText string) {
	fmt.Println(errorText)
	fmt.Print("Попробуйте еще раз: ")
}

func clearConsole() {
	fmt.Print("\033[H\033[2J")
}
