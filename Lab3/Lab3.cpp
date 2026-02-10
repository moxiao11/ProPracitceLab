#include <filesystem>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <map>
#include <algorithm>
#include <cctype>
using namespace std;

int main() {
    /* TODO: you should read the file test.txt and then count the number of every kind of words */


    /* ---------------------------------------------------------------------------------*/

    string max_word;
    int max_size = 0;
    /* TODO: please find the max number of all words , and then print it  */


    cout << max_word << " " << max_size << endl;

    /*-------------------------------------------------------------------*/

    map<char, int> cnt;
    /* TODO: flip the string of max_length_word and then count the number of every alpha , please the the HashMap named cnt to count ,
     *  type converts from char to int */

    /*------------------------------------------------------------------*/
    for (auto &c : cnt) {
        cout << c.first << " " << c.second << endl;
    }

    /* TODO: convert the string into uppercase and erase the max number alpha, the print the end word  */
    char most_char = 0;
    int most_count = 0;


    cout << max_word << endl;

    return 0;
}
