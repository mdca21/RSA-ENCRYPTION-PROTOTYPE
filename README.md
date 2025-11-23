Raw prototype of a C++ implementation of the RSA Algorithm.
This prototype is able to encrypt/decrypt a maximum of 5 digits hash, any larger hash can lead to wrong encryption.
For finding the first 2 prime numbers I used the sieve of Atkin algorithm and also I used the rand() function to randomize the choice of the primes.
This code is just a proof of concept for rapidly understanding the implementation, and I'm looking to strengthen the security of this algorithm by using 1024 bit
numbers instead of just 124 bits numbers.
This prototype is just a part of a bigger project in which I'm working on, an encryption/decryption of an image project, using AES(simmetric encryption) and RSA 
just for the AES key.

