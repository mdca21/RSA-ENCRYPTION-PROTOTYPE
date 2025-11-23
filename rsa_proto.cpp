#include <iostream>
#include <cmath>
#include <tuple>
#include <numeric>
#include <vector>
#include <cstdlib>

using namespace std;

long long invers_modulear(long long e, long long m) {
    long long m0 = m;
    long long x = 1;
    long long y = 0;
    long long a = e;
    long long b = m;

    while (b != 0) {
        long long q = a / b;
        long long temp_a = a;
        a = b;
        b = temp_a % b;
        
        long long temp_x = x;
        x = y;
        y = temp_x - q * y;
    }
    
    if (x < 0) {
        x += m0;
    }
    return x;
}


long long modulear_power(long long base, long long exp, long long module) {
    long long result = 1;
    base %= module;

    while (exp > 0) {
        if (exp % 2 == 1) {
            result = (result * base) % module;
        }
        exp /= 2;
        base = (base * base) % module;
    }
    return result;
}

// ------------------------------------------------------------------

long long encryption_rsa(long long M, long long e, long long n) {
    return modulear_power(M, e, n);
}

long long decryption_rsa(long long C, long long d, long long n) {
    return modulear_power(C, d, n);
}

// ------------------------------------------------------------------

int sieveOfAtkin() {

    vector<int> arr(1000);
     arr[2] = arr[3] =1;

    for(int x = 1; x * x <= 999; x++) {
        for(int y = 1; y * y <= 999; y++) {

            int n = (4 * x * x) + (y * y);
            if(n <= 999 && (n % 12 == 1 || n % 12 == 5)) 
                arr[n] = (arr[n] + 1) % 2;

            n = (3 * x * x) + (y * y);
            if(n <= 999 && n % 12 == 7) 
                arr[n] = (arr[n] + 1) % 2;

            n = (3 * x * x) - (y * y);
            if(x > y && n <= 999 && n % 12 == 11) 
                arr[n] = (arr[n] + 1) % 2;
        }
    }

    
    for (int i = 5; i * i <= 999; i++) {
        if (arr[i] == 0) continue;
        for (int j = i * i; j <= 999; j += i * i)
            arr[j] = 0;
    }

    
    vector<int> primes;
    for (int i = 2; i <= 999; i++) {
        if (arr[i] == 1 && i>99) {
            primes.push_back(i);
        }
    }

    int l = size(primes);

    int random_index = rand()%(l+1);

    return primes[random_index];
}
int main() {
    unsigned  long long p = sieveOfAtkin();
    unsigned long long q = sieveOfAtkin();
    unsigned long long n = p * q;
    unsigned long long phi_n = (p - 1) * (q - 1);
    unsigned long long e = 3; 
    unsigned long long M,C;
    unsigned long long d = invers_modulear(e, phi_n);
    
//MENU
    cout <<"RSA Encryption prototype\n";
    cout <<"----by Raciula Sorin Adriano----\n";
    while(true)
    {
        cout << "\nSelect:\n[1] Encryption\n[2] Decryption\n[3] Show public key\n[4] Show private key\n";
        int selection;cin >> selection;
        if(selection==1)
            {cout <<"Enter hash:(maximum 5 digits integer) ";cin>>M;cout <<encryption_rsa(M,e,n);}
        if(selection==2)
           {cout <<"Enter hash:(maximum 5 digits integer) ";cin>>M; cout <<decryption_rsa(M,d,n);}
        if(selection==3)
            cout << "Public key(" << e << ", " << n << ")\n";
        if(selection==4)
            cout << "Private key(" << d << ", " << n << ")\n";
    }
//END MENU
    return 0;
}