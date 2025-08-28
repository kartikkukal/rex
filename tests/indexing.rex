let csv_string = input("Enter CSV Values: ");

let values = array();

let buffer = "";
let iterator = 0;

while iterator < length(csv_string) {

    let character = get(csv_string, iterator);
    
    if character == "," {
        values = append(values, buffer);
        buffer = "";
    } else if (character != " ") && (character != "l") {
        buffer = append(buffer, character);
    }

    iterator = iterator + 1;
}

if buffer != "" {
    values = append(values, buffer);
}

println(values);