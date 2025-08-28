let layers = integer(input("Enter number of layers: "));

let i = 1;
while i <= layers {
    let j = 1;
    while j <= i {
        print("*");
        j += 1;
    }
    println();
    i += 1;
}
