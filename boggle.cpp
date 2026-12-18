#ifndef RECCHECK
#include <iostream>
#include <vector>
#include <string>
#include <set>
#include <random>
#include <iomanip>
#include <fstream>
#include <exception>
#endif

#include "boggle.h"

std::vector<std::vector<char> > genBoard(unsigned int n, int seed)
{
	//random number generator
	std::mt19937 r(seed);

	//scrabble letter frequencies
	//A-9, B-2, C-2, D-4, E-12, F-2, G-3, H-2, I-9, J-1, K-1, L-4, M-2, 
	//N-6, O-8, P-2, Q-1, R-6, S-4, T-6, U-4, V-2, W-2, X-1, Y-2, Z-1
	int freq[26] = {9,2,2,4,12,2,3,2,9,1,1,4,2,6,8,2,1,6,4,6,4,2,2,1,2,1};
	std::vector<char> letters;
	for(char c='A'; c<='Z';c++)
	{
		for(int i=0;i<freq[c-'A'];i++)
		{
			letters.push_back(c);
		}
	}
	std::vector<std::vector<char> > board(n);
	for(unsigned int i=0;i<n;i++)
	{
		board[i].resize(n);
		for(unsigned  int j=0;j<n;j++)
		{
			board[i][j] = letters[(r() % letters.size())];
		}
	}
	return board;
}

void printBoard(const std::vector<std::vector<char> >& board)
{
	unsigned int n = board.size();
	for(unsigned int i=0;i<n;i++)
	{
		for(unsigned int j=0;j<n;j++)
		{
			std::cout << std::setw(2) << board[i][j];
		}
		std::cout << std::endl;
	}
}

std::pair<std::set<std::string>, std::set<std::string> > parseDict(std::string fname)
{
	std::ifstream dictfs(fname.c_str());
	if(dictfs.fail())
	{
		throw std::invalid_argument("unable to open dictionary file");
	} 
	std::set<std::string> dict;
	std::set<std::string> prefix;
	std::string word;
	while(dictfs >> word)
	{
		dict.insert(word);
		for(unsigned int i=word.size()-1;i>=1;i--)
		{
			prefix.insert(word.substr(0,i));
		}
	}
	prefix.insert("");
	return make_pair(dict, prefix);
}

std::set<std::string> boggle(const std::set<std::string>& dict, const std::set<std::string>& prefix, const std::vector<std::vector<char> >& board)
{
	std::set<std::string> result;
	for(unsigned int i=0;i<board.size();i++)
	{
		for(unsigned int j=0;j<board.size();j++)
		{
			boggleHelper(dict, prefix, board, "", result, i, j, 0, 1);
			boggleHelper(dict, prefix, board, "", result, i, j, 1, 0);
			boggleHelper(dict, prefix, board, "", result, i, j, 1, 1);
		}
	}
	
	return result;
}

bool boggleHelper(const std::set<std::string>& dict, const std::set<std::string>& prefix, const std::vector<std::vector<char> >& board, 
								   std::string word, std::set<std::string>& result, unsigned int r, unsigned int c, int dr, int dc)
{
//add your solution here!

	// check if we went off the board
	// (r and c are unsigned so they can't be negative, just check if too big)
	unsigned int boardSize = board.size();
	if(r >= boardSize || c >= boardSize)
	{
		// we are off the board so we can't add any more letters
		return false;
	}

	// add the letter at this spot to the word
	std::string newWord = word + board[r][c];

	// check if the new word is a prefix of some longer word
	bool isAPrefix = false;
	if(prefix.find(newWord) != prefix.end())
	{
		isAPrefix = true;
	}

	// check if the new word is a real word
	bool isARealWord = false;
	if(dict.find(newWord) != dict.end())
	{
		isARealWord = true;
	}

	// if its not a prefix then there's no point going further (backtrack)
	if(isAPrefix == false)
	{
		if(isARealWord == true)
		{
			result.insert(newWord);
			return true;
		}
		else
		{
			return false;
		}
	}

	// it IS a prefix so keep going in the same direction
	unsigned int nextRow = r + dr;
	unsigned int nextColumn = c + dc;
	bool foundALongerWord = boggleHelper(dict, prefix, board, newWord, result, nextRow, nextColumn, dr, dc);

	if(foundALongerWord == true)
	{
		// a longer word was already added so don't add this shorter one
		return true;
	}

	// no longer word was found so add this one if it's a real word
	if(isARealWord == true)
	{
		result.insert(newWord);
		return true;
	}

	return false;
}