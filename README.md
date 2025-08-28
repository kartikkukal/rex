## Introduction
Rex is a high-level, interpreted, dynamically typed programming language with syntax inspired by python and javascript.

## Examples
### Hello world
```
println("Hello World!");
```
### Fibonacci series
```
let limit = 10;
let series = array(0, 1);
while limit > 0 {
	let length = length(series);
	let first = get(series, length - 1);
	let second = get(series, length - 2);
	series = append(series, first + second);

	limit = limit - 1;
}
```
