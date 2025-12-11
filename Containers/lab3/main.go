package main

import (
	"fmt"
	"lab3/containers"
)

func main() {
	list := containers.NewSLList()
	
	list.AddToHead("first")
	list.AddToTail("second")
	list.AddToTail("third")
	list.AddToTail("fourth")
	list.AddToTail("fifth")
	
	fmt.Println("Original list:", list.String())
	fmt.Println("Size:", list.Size())
	
	err := list.SaveToBinaryFile("list.bin")
	if err != nil {
		fmt.Printf("Save error: %v\n", err)
		return
	}
	
	list2 := containers.NewSLList()
	err = list2.LoadFromBinaryFile("list.bin")
	if err != nil {
		fmt.Printf("Load error: %v\n", err)
		return
	}
	
	fmt.Println("\nLoaded list:", list2.String())
	fmt.Println("Loaded size:", list2.Size())
}

func min(a, b int) int {
	if a < b {
		return a
	}
	return b
}