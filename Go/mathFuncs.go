package main

import (
	"fmt"
	"io"
	"os"
)

func extendedEuclid(a, b int128) (int128, int128, int128) {
	if b == 0 {
		return a, 1, 0
	}

	nod, u1, v1 := extendedEuclid(b, a%b)
	u := v1
	v := u1 - (a/b)*v1

	return nod, u, v
}

func shamirCrypt(inputFile string) {
	var p, a, b int128
	readShamirParameters(&p, &a, &b)

	if gcd(a, p) != 1 || gcd(b, p) != 1 {
		panic("Числа a и b должны быть взаимно простыми с p")
	}

	aInv := modInv(a, p-1)
	bInv := modInv(b, p-1)

	M1file := "M1.txt"
	M2file := "M2.txt"
	M3file := "M3.txt"
	outputFile := "output.txt"

	in, err := os.Open(inputFile)
	if err != nil {
		panic("Не удалось открыть входной файл: " + inputFile)
	}
	defer in.Close()

	out1, err := os.Create(M1file)
	if err != nil {
		panic("Не удалось создать файл M1.txt")
	}
	defer out1.Close()

	out2, err := os.Create(M2file)
	if err != nil {
		panic("Не удалось создать файл M2.txt")
	}
	defer out2.Close()

	out3, err := os.Create(M3file)
	if err != nil {
		panic("Не удалось создать файл M3.txt")
	}
	defer out3.Close()

	outFinal, err := os.Create(outputFile)
	if err != nil {
		panic("Не удалось создать файл output.txt")
	}
	defer outFinal.Close()

	buffer := make([]byte, 1)
	for {
		_, err := in.Read(buffer)
		if err == io.EOF {
			break
		}
		if err != nil {
			panic("Ошибка чтения файла")
		}

		m := int128(buffer[0])
		m1 := modPow(m, a, p)
		out1.Write([]byte{byte(m1)})

		m2 := modPow(m1, b, p)
		out2.Write([]byte{byte(m2)})

		m3 := modPow(m2, aInv, p)
		out3.Write([]byte{byte(m3)})

		result := modPow(m3, bInv, p)
		outFinal.Write([]byte{byte(result)})
	}

	fmt.Println("Шифрование завершено успешно!")
	fmt.Println("Созданы файлы:")
	fmt.Println("M1.txt - результаты первого шага")
	fmt.Println("M2.txt - результаты второго шага")
	fmt.Println("M3.txt - результаты третьего шага")
	fmt.Println("output.txt - итоговый результат")
}

func solveDiophantine(a, b, c int128, x, y *int128, chainFractions *[]int128) {
	nod := gcd(gcd(a, b), c)
	finalCoef := c / nod

	a /= nod
	b /= nod
	c /= nod

	numerator := a
	denominator := b

	termCount := 0
	for denominator != 1 {
		*chainFractions = append(*chainFractions, numerator/denominator)
		remains := numerator % denominator
		numerator = denominator
		denominator = remains
		termCount++
	}

	finalNumerator := int128(1)
	finalDenominator := (*chainFractions)[termCount-1]

	for i := len(*chainFractions) - 2; i >= 0; i-- {
		finalNumerator = (*chainFractions)[i]*finalDenominator + finalNumerator
		finalNumerator, finalDenominator = finalDenominator, finalNumerator
	}

	if termCount%2 == 1 {
		*x = -1 * finalNumerator * finalCoef
	} else {
		*x = finalNumerator * finalCoef
	}

	if termCount%2 == 0 {
		*y = -1 * finalDenominator * finalCoef
	} else {
		*y = finalDenominator * finalCoef
	}
}

func mitmAttackByte(byteVal, p, a, b, c, cInv int128) int128 {
	m1 := modPow(byteVal, a, p)
	m1Modified := modPow(m1, c, p)
	m2Prime := modPow(m1Modified, b, p)
	m2Restored := modPow(m2Prime, cInv, p)
	aInv := modInv(a, p-1)
	m3 := modPow(m2Restored, aInv, p)

	return m3
}
