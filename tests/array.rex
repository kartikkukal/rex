let max = integer(input("Elements to insert: "));
let array = array();

let i = 1;
while i <= max {
    let new = array();
    let j = 1;
    while j <= i {
        new = append(new, string(j));
        j = j + 1;
    }
    array = append(array, new);
    i = i + 1;
}

println(array);