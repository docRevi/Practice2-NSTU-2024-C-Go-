package main

import (
	"bufio"
	"fmt"
	"os"
	"strconv"
)

type int128 int64

func (i int128) String() string {
	return fmt.Sprintf("%d", int64(i))
}

func expModule() {
	var a, x, p int128
	inputError := "Ошибка ввода. Введите 3 целых числа"
	invalidP := "Ошибка. Число p должно быть простым"

	reader := bufio.NewReader(os.Stdin)
	for {
		fmt.Print("Введите a, x, p: ")
		input, _ := reader.ReadString('\n')
		
		var a64, x64, p64 int64
		_, err := fmt.Sscanf(input, "%d %d %d", &a64, &x64, &p64)
		if err != nil {
			userInputError(inputError)
			continue
		}
		
		a, x, p = int128(a64), int128(x64), int128(p64)
		
		if !millerTest(p, 8) {
			userInputError(invalidP)
			continue
		}
		break
	}

	result := modPow(a, x, p)
	fmt.Printf("%d^%d mod %d = %d\n", a, x, p, result)
}

func modInverse1() {
	var c, m int128
	inputError := "Введите 2 целых числа."
	invalidArgument := "m должно быть больше 0. c и m должны быть взаимно простыми."

	reader := bufio.NewReader(os.Stdin)
	for {
		fmt.Print("Введите c и m: ")
		input, _ := reader.ReadString('\n')
		
		var c64, m64 int64
		_, err := fmt.Sscanf(input, "%d %d", &c64, &m64)
		if err != nil {
			userInputError(inputError)
			continue
		}
		
		c, m = int128(c64), int128(m64)
		
		if m < 1 {
			userInputError(invalidArgument)
			continue
		} else if gcd(c, m) != 1 {
			userInputError(invalidArgument)
			continue
		}
		break
	}

	_, u, _ := extendedEuclid(c, m)
	d := (u%m + m) % m

	fmt.Printf("%d*d mod %d = 1\n", c, m)
	fmt.Printf("d = %d\n\n", d)
}

func modInverse2() {
	var c, m int128
	inputError := "Введите 2 целых числа"
	invalidArgument := "m должно быть больше 0. Числа c и m должны быть взаимно простыми."

	reader := bufio.NewReader(os.Stdin)
	for {
		fmt.Print("Введите c и m: ")
		input, _ := reader.ReadString('\n')
		
		var c64, m64 int64
		_, err := fmt.Sscanf(input, "%d %d", &c64, &m64)
		if err != nil {
			userInputError(inputError)
			continue
		}
		
		c, m = int128(c64), int128(m64)
		
		if m < 1 {
			userInputError(invalidArgument)
			continue
		} else if gcd(c, m) != 1 {
			userInputError(invalidArgument)
			continue
		}
		break
	}

	_, u, _ := extendedEuclid(c, m)
	d := (u%m + m) % m

	fmt.Printf("%d^(-1) mod %d = %d\n\n", c, m, d)
}

func solveDiophant() {
	a := int128(275)
	b := int128(145)
	d := int128(10)
	var x, y int128
	chainFractions := []int128{}

	solveDiophantine(a, b, d, &x, &y, &chainFractions)
	fmt.Printf("Найденный X: %d\n", x)
	fmt.Printf("Найденный Y: %d\n", y)

	fmt.Print("Цепная дробь: [")
	for i, fraction := range chainFractions {
		fmt.Print(fraction)
		if i == 0 {
			fmt.Print("; ")
		} else if i != len(chainFractions)-1 {
			fmt.Print(", ")
		}
	}
	fmt.Println("]")

	fmt.Printf("Решение уравнения: %d*x + %d*y = %d:\n", a, b, d)
	fmt.Printf("x = %d\ny = %d\n\n", x, y)
}

func readShamirParameters(p, a, b *int128) {
	inputError := "Введите 3 целых числа."
	invalidArguments := "p, a и b не могут быть меньше 1. Также a и b не могут быть больше p."

	reader := bufio.NewReader(os.Stdin)
	for {
		fmt.Print("Введите p, a и b: ")
		input, _ := reader.ReadString('\n')
		
		var p64, a64, b64 int64
		_, err := fmt.Sscanf(input, "%d %d %d", &p64, &a64, &b64)
		if err != nil {
			userInputError(inputError)
			continue
		}
		
		*p, *a, *b = int128(p64), int128(a64), int128(b64)
		
		if *p < 1 || *a < 1 || *b < 1 || *a > *p || *b > *p {
			userInputError(invalidArguments)
			continue
		}
		break
	}
}

func shamir() {
	filePathError := "Ошибка ввода. Такого файла не существует."

	reader := bufio.NewReader(os.Stdin)
	var inputFile string
	var err error

	for {
		inputFile, err = reader.ReadString('\n')
		if err != nil {
			fmt.Printf("Ошибка: %s\n", filePathError)
			fmt.Print("Попробуйте еще раз: ")
			continue
		}
		inputFile = inputFile[:len(inputFile)-1] // Remove newline

		file, err := os.Open(inputFile)
		if err != nil {
			fmt.Printf("Ошибка: %s\n", filePathError)
			fmt.Print("Попробуйте еще раз: ")
			continue
		}
		file.Close()
		break
	}

	shamirCrypt(inputFile)
}

func mitmAttackFile() {
	filePathError := "Ошибка ввода. Такого файла не существует."

	reader := bufio.NewReader(os.Stdin)
	var inputFile string
	var err error

	for {
		inputFile, err = reader.ReadString('\n')
		if err != nil {
			fmt.Printf("Ошибка: %s\n", filePathError)
			fmt.Print("Попробуйте еще раз: ")
			continue
		}
		inputFile = inputFile[:len(inputFile)-1] // Remove newline

		file, err := os.Open(inputFile)
		if err != nil {
			fmt.Printf("Ошибка: %s\n", filePathError)
			fmt.Print("Попробуйте еще раз: ")
			continue
		}
		file.Close()
		break
	}

	outputFile := "MitMDemo.txt"
	var c int128

	var a, b, p int128
	readShamirParameters(&p, &a, &b)

	if gcd(a, p) != 1 || gcd(b, p) != 1 {
		panic("Числа a и b должны быть взаимно простыми с p")
	}

	fmt.Println("Введите взаимнопростое с p-1 целое число с для симуляции атаки")

	for {
		fmt.Print("Введите c: ")
		input, _ := reader.ReadString('\n')
		c64, err := strconv.ParseInt(input[:len(input)-1], 10, 64)
		if err != nil {
			fmt.Println("Ошибка: Введите целое число")
			continue
		}
		c = int128(c64)

		if c < 0 || gcd(c, p-1) != 1 {
			fmt.Println("Ошибка: Число с должно быть простым и взаимнопростым с p-1")
			fmt.Println("Попробуйте еще раз.")
			continue
		}
		break
	}

	cInv := modInv(c, p-1)

	testIn, err := os.Open(inputFile)
	if err != nil {
		panic("Не удалось открыть файл")
	}
	defer testIn.Close()

	buffer := make([]byte, 1)
	testIn.Read(buffer)
	testIn.Close()

	firstMessage := int128(buffer[0])
	m3Intercepted := mitmAttackByte(firstMessage, p, a, b, c, cInv)

	foundB := int128(0)
	for bCandidate := int128(1); bCandidate < p; bCandidate++ {
		if modPow(firstMessage, bCandidate, p) == m3Intercepted {
			foundB = bCandidate
			break
		}
	}

	if foundB == 0 {
		panic("Ева не смогла найти ключ b")
	}

	foundBInv := modInv(foundB, p-1)

	fmt.Printf("Ева нашла ключ Боба: b = %d\n", foundB)
	fmt.Printf("Ева вычислила b_inv = %d\n", foundBInv)

	in, err := os.Open(inputFile)
	if err != nil {
		panic("Не удалось открыть файлы")
	}
	defer in.Close()

	out, err := os.Create(outputFile)
	if err != nil {
		panic("Не удалось создать файл")
	}
	defer out.Close()

	fmt.Println("Начало MitM атаки на файл...")

	buffer = make([]byte, 1)
	byteCount := 0

	for {
		_, err := in.Read(buffer)
		if err != nil {
			break
		}

		originalByte := int128(buffer[0])
		m3 := mitmAttackByte(originalByte, p, a, b, c, cInv)
		decrypted := modPow(m3, foundBInv, p)
		out.Write([]byte{byte(decrypted)})

		byteCount++
		if byteCount%100 == 0 {
			fmt.Printf("Обработано %d байт\n", byteCount)
		}
	}

	in.Close()
	out.Close()

	fmt.Printf("MitM атака завершена! Обработано %d байт\n", byteCount)
	fmt.Printf("Расшифрованный файл: %s\n", outputFile)
}
