#ifndef HASH_H
#define HASH_H

#include <iostream>
#include <cmath>
#include <random>
#include <chrono>
#include <ctime>
#include <cstdlib>

typedef std::size_t HASH_INDEX_T;

struct MyStringHash {
    HASH_INDEX_T rValues[5] { 983132572, 1468777056, 552714139, 984953261, 261934300 };
    MyStringHash(bool debug = true)
    {
        if(false == debug){
            generateRValues();
        }
    }
    // hash function entry point (i.e. this is h(k))
    HASH_INDEX_T operator()(const std::string& k) const
    {
        // Add your code here
        //array to hold substring
        unsigned long long w[5]= {0};
        //start at last character
        int position = k.length()-1;
        //get substrings from left to right
        for(int i=4; i>=0 ; i--){
            //curr value
            unsigned long long value=0;
            for(int j=5; j>=0; j--){
              if(position-j>=0){
                char curr = k[position-j];
                //convert current char to num
                value= letterDigitToNumber(curr) + value*36;
              }
            }
            //move 6 over to the left
            position-=6;
            //keep answer
            w[i]=value;
        }
        //for(int i=0; i<5; i++){
         // std::cout<<"w[x]= " << w[i] << std::endl;
        //}
        unsigned long long hashVal=0;
        //sum all the numbers
        for(int i=0; i<5;i++){
          hashVal+=rValues[i]*w[i];
        }
        return hashVal;
    }

    // A likely helper function is to convert a-z,0-9 to an integral value 0-35
    HASH_INDEX_T letterDigitToNumber(char letter) const
    {
        // Add code here or delete this helper function if you do not want it
        //uppercase
        if( letter>='A' && letter<='Z'){
          return (letter-'A');
        }
        //number
        else if(letter>='0' && letter<='9'){
          return (letter-'0')+26;
        }
        //lower case
        else if(letter>='a' && letter<='z'){
          return letter-'a';
        }

      return 0;
    }

    // Code to generate the random R values
    void generateRValues()
    {
        // obtain a seed from the system clock:
        unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
        std::mt19937 generator (seed);  // mt19937 is a standard random number generator

        // Simply call generator() [it has an operator()] to get another random number
        for(int i{ 0 }; i < 5; ++i)
        {
            rValues[i] = generator();
        }
    }
};

#endif
