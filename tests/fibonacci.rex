let series = array(1, 1);

let iterator = 0;

while iterator < 50 {
    let length = length(series);

    let first = get(series, length - 1);
    let second = get(series, length - 2);

    let next = first + second;
    series = append(series, next);

    iterator = iterator + 1;
}

println(series);