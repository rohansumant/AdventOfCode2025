package main

import (
	"bufio"
	"fmt"
	"math"
	"os"
	"strconv"
	"strings"
)

func count(s string) int64 {
	n := len(s)
	ans := int64(0)
	for i := 2; i < n; i += 2 {
		limit := i / 2
		curr := int64(9)
		for j := 1; j < limit; j++ {
			curr *= 10
		}
		ans += curr
	}
	if n%2 == 0 {
		fh := s[:n/2]
		sh := s[n/2:]
		m := len(fh)
		curr := int64(0)
		for i, e := range fh {
			var opts int64
			if i == 0 {
				opts = int64(1 + e - '1')
			} else {
				opts = int64(1 + e - '0')
			}
			curr += opts * int64(math.Pow(10, float64(m-i-1)))
		}
		ifh, _ := strconv.ParseInt(fh, 10, 64)
		ish, _ := strconv.ParseInt(sh, 10, 64)
		if ifh < ish {
			curr--
		}
		ans += curr
	}
	fmt.Println(s, ans)
	return ans
}

func main() {
	scanner := bufio.NewScanner(os.Stdin)
	scanner.Scan()
	ranges := strings.Split(scanner.Text(), ",")
	ans := int64(0)
	for _, r := range ranges {
		nums := strings.Split(r, "-")
		fmt.Println(r)
		curr := count(nums[1])
		xx, _ := strconv.ParseInt(nums[0], 10, 64)
		curr -= count(strconv.FormatInt(xx-1, 10))
		fmt.Println("curr", curr)
		ans += curr
	}
	fmt.Println(ans)
}
