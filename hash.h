#ifndef HASH_H
#define HASH_H

#include <iostream>
#include <cmath>
#include <random>
#include <chrono>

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
        unsigned long long w[5] = {0,0,0,0,0};
        int length = k.size();

        for(int i = 0; i < 5; i++){
          //back of w gets filled out first
          //so, since each item in w is worth 6 letters/numbers
          //then, the first 6 of k is the w[4]
          //the next 6 is w[3]
          //hence, we can find the end index as:
          int end = length - 6 * (4-i);

          //k may not take up all 30 characters that w can take in
          if(end > 0){
            int start;
            //k may not necessarily be able to be broken up into
            //all 6 character chunks
            //hence, handle the case where the first n characters
            //are not necessarily 6
            //e.g. abc[some 6 char chunk]
            //if we did start = end - 6 you'd get -3
            if(end - 6 >= 0){
              start = end - 6;
            }
            else{
              start = 0;
            }

            unsigned long long val = 0;
            //the in class method for polynomials is
            //(((... + a2 * r) + a1 * r) + a0 * r)
            //this nested structure can be produced with a running
            //sum and a for loop
            for(int j = start; j < end; j++){
              val = val * 36 + letterDigitToNumber(k[j]);
            }
            w[i] = val;
          }
        }
        unsigned long long result = 0;
        for(int i = 0; i < 5; i++){
          //this is the h(k) = (r[0] * w[0] + ...) step
          result += rValues[i] * w[i];
        }

        return result;
    }

    // A likely helper function is to convert a-z,0-9 to an integral value 0-35
    HASH_INDEX_T letterDigitToNumber(char letter) const
    {
      if(letter >= 'a' && letter <= 'z'){
        return letter - 'a';
      }
      return letter - '0' + 26;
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
