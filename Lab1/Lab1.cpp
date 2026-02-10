#include <iostream>
#include <vector>
using namespace std;
/* you may add the header file in here */

bool is_prime (int x) {
    /* TODO: now you should judge whether a number is a prime or not */
}


void memory_prime(vector<int> & primes,int n) {
    /*TODO: now you hava a number n ,please storage the primes between 1 and n into the vector v
     * you may use the function that judge whether a number is a prime or not.
     */
}



void iteration_for(const vector<int> &v) {
    /*TODO: now you hava a vector v including the primes,you should use the range-based for loop
     * to print all primes storaging in the v.
     */
}


void iteration(const vector<int> &v) {
    /*TODO: now you hava a vector v include the primes
     *  you should use the iterator to print all primes storaging in the v
     */
}


int sum(const vector<int>&v ) {
    /*TODO: return the sum of v including the primes*/
}


int main() {
    vector<int>primes ;
    int n ;cin >> n ;
    memory_prime(primes , n) ;
    iteration_for(primes);
    iteration(primes) ;
    cout <<sum(primes) <<endl ;
    return 0 ;
}