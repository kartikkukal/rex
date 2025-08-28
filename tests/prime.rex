let maximum = integer(input("Maximum number: "));
let primes = array();

let number = 1;
while number <= maximum {

    print(number, " = ");
    let prime = true;
    
    let i = 2;
    while i < ((number / 2) + 1) {
        if number % i == 0 {
            prime = false;
        }
        i += 1;
    }

    if prime {
        print(number, " (Prime)");
        primes = append(primes, number);
        
    } else {
        let factors = array();
        let buffer = number;

        while buffer > 1 {

            i = 1;
            while i < length(primes) {

                let prime = get(primes, i);
                if buffer % prime == 0 {
                    factors = append(factors, prime);
                    buffer = buffer / prime;
                }

                i += 1;
            }
        }
    
        i = 0;
        let first = true;

        while i < length(factors) {

            if !first {
                print(" x ");
            }

            print(get(factors, i));
            first = false;

            i += 1;
        }
    }
    
    println();
    number += 1;
}
