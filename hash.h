#ifndef HASH_H
#define HASH_H

#include <iostream>
#include <cmath>
#include <random>
#include <chrono>
#include <string>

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
        // this array holds the 5 numbers w[0] to w[4]
        unsigned long long wValues[5];
        // set all of them to zero first so the empty ones stay zero
        wValues[0] = 0;
        wValues[1] = 0;
        wValues[2] = 0;
        wValues[3] = 0;
        wValues[4] = 0;

        int lengthOfString = k.length();

        // we start filling from w[4] and go backwards
        int currentWIndex = 4;

        // this is where the current group of 6 ends (start at the end of the string)
        int endOfGroup = lengthOfString;

        while(endOfGroup > 0)
        {
            // figure out where this group starts
            int startOfGroup = endOfGroup - 6;
            if(startOfGroup < 0)
            {
                startOfGroup = 0;
            }

            // make an array of 6 numbers for the letters, put zeros first
            unsigned long long letterValues[6];
            for(int i = 0; i < 6; i++)
            {
                letterValues[i] = 0;
            }

            // how many letters are actually in this group
            int howManyLetters = endOfGroup - startOfGroup;

            // the letters go in the END of the array (leading zeros go in front)
            int positionInArray = 6 - howManyLetters;
            for(int i = startOfGroup; i < endOfGroup; i++)
            {
                letterValues[positionInArray] = letterDigitToNumber(k[i]);
                positionInArray = positionInArray + 1;
            }

            // now convert base 36 to decimal without using pow()
            // ((((a1*36 + a2)*36 + a3)*36 + a4)*36 + a5)*36 + a6
            unsigned long long total = 0;
            for(int i = 0; i < 6; i++)
            {
                total = total * 36;
                total = total + letterValues[i];
            }

            // save it in the w array
            wValues[currentWIndex] = total;

            // move to the next group (the one before this one)
            currentWIndex = currentWIndex - 1;
            endOfGroup = endOfGroup - 6;
        }

        // print the w values (this was for debugging, I left it commented out)
        // for(int i = 0; i < 5; i++)
        // {
        //     std::cout << "w[" << i << "] = " << wValues[i] << std::endl;
        // }

        // now multiply each r by each w and add them all together
        unsigned long long hashResult = 0;
        for(int i = 0; i < 5; i++)
        {
            unsigned long long rTimesW = (unsigned long long)rValues[i] * wValues[i];
            hashResult = hashResult + rTimesW;
        }

        return hashResult;
    }

    // A likely helper function is to convert a-z,0-9 to an integral value 0-35
    HASH_INDEX_T letterDigitToNumber(char letter) const
    {
        char theLetter = letter;

        // if its uppercase make it lowercase
        if(theLetter >= 'A' && theLetter <= 'Z')
        {
            theLetter = theLetter - 'A' + 'a';
        }

        HASH_INDEX_T valueToReturn = 0;

        if(theLetter >= 'a' && theLetter <= 'z')
        {
            // a is 0, b is 1, ... z is 25
            valueToReturn = theLetter - 'a';
        }
        else if(theLetter >= '0' && theLetter <= '9')
        {
            // '0' is 26, '1' is 27, ... '9' is 35
            valueToReturn = (theLetter - '0') + 26;
        }
        else
        {
            // shouldn't happen since we only get letters and digits
            valueToReturn = 0;
        }

        return valueToReturn;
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