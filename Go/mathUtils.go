package main

import (
	"math/rand"
	"time"
)

func gcd(a, b int128) int128 {
	if b == 0 {
		return a
	}
	return gcd(b, a%b)
}

func modInv(a, p int128) int128 {
	t := int128(0)
	newt := int128(1)
	r := p
	newr := a

	for newr != 0 {
		quotient := r / newr
		t, newt = newt, t-quotient*newt
		r, newr = newr, r-quotient*newr
	}

	if r > 1 {
		panic("Число не обратимо по модулю")
	}
	if t < 0 {
		t += p
	}
	return t
}

func modPow(a, exp, p int128) int128 {
	result := int128(1)
	base := a % p

	for exp > 0 {
		if exp&1 == 1 {
			result = (result * base) % p
		}
		base = (base * base) % p
		exp >>= 1
	}
	return result
}

func millerTest(n int128, t int) bool {
	if n == 2 || n == 3 || n == 5 || n == 7 {
		return true
	}
	if n < 10 {
		return false
	}

	rand.Seed(time.Now().UnixNano())
	nums := make(map[int128]bool)

	for len(nums) < t {
		num := int128(rand.Int63n(int64(n-2))) + 2
		nums[num] = true
	}

	for a := range nums {
		result := modPow(a, n-1, n)
		if result != 1 {
			return false
		}
	}

	return true
}
