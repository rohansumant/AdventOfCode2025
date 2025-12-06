package main

import (
	"bufio"
	"fmt"
	"os"
	"strconv"
)

func abs(x int) int {
	if x < 0 {
		return -x
	}
	return x
}

func main() {
	scanner := bufio.NewScanner(os.Stdin)
	ls := make([]string, 0, 100)
	for scanner.Scan() {
		line := scanner.Text()
		ls = append(ls, line)
	}
	curr := 50
	ans := 0
	for _, s := range ls {
		mul := 1
		if s[0] == 'L' {
			mul = -1
		}
		delta, _ := strconv.Atoi(s[1:])
		if delta == 0 {
			continue
		}
		prev := curr
		curr += mul * delta % 100
		ans += delta / 100
		if prev != 0 && (curr <= 0 || curr > 99) {
			ans++
		}
		curr %= 100
		if curr < 0 {
			curr += 100
		}
		fmt.Println(curr, ans)
	}
	fmt.Println(ans)
}
