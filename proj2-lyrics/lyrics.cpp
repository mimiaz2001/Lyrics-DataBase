#include "include/lyrics.h"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

string cleanToken(const string& token) {
  string partOfString;
  bool alphaThere = false;
  int n1 = 0, n2 = 0;

  for (int i = 0; i < token.size(); i++) {
    if (!ispunct(token.at(i))) {
      n1 = i;
      break;
    }
  }

  for (int j = token.size() - 1; j >= 0; j--) {
    if (!ispunct(token.at(j))) {
      n2 = j;
      break;
    }
  }

  partOfString = token.substr(n1, (n2 - n1) + 1);

  for (int i = 0; i < partOfString.size(); i++) {
    if (isalpha(partOfString.at(i))) {
      partOfString.at(i) = tolower(partOfString.at(i));
      alphaThere = true;
    }
  }

  partOfString = (alphaThere) ? partOfString : "";

  return partOfString;
}

set<string> gatherTokens(const string& text) {
  // TODO student
  set<string> tokens;
  string word;
  stringstream oss(text);

  while (oss >> word) {
    word = cleanToken(word);

    if (!word.empty()) {
      tokens.insert(word);
    }
  }
  return tokens;
}

int buildIndices(const string& filename,
                 map<string, set<string>>& inverted_index,
                 map<string, string>& artist_index) {
  ifstream file(filename);  // file reading preperation
  string lyrics, artist, songName;

  set<string> lyricsBrokeUp;

  if (file.is_open()) {
    while (
        !file.eof()) {  // make three seperate getlines one per info (use eof())
      getline(file, songName, '\n');
      getline(file, artist, '\n');
      getline(file, lyrics, '\n');

      lyricsBrokeUp = gatherTokens(lyrics);

      for (string token :
           lyricsBrokeUp) {  // best way to track with the same word?

        if (!songName.empty()) {
          inverted_index[token].insert(songName);
        }
      }
      if (!songName.empty()) {
        artist_index.emplace(songName, artist);
      }
    }

  } else {

    return 0;
  }
  return artist_index.size();
}

set<string> findQueryMatches(const map<string, set<string>>& index,
                             const string& sentence) {
  stringstream iss(sentence);
  string query;
  vector<string> allWords;

  set<string> finalResult = {};

  while (iss >> query) {  // get all queries
    allWords.push_back(query);
  }

  for (int i = 0; i < allWords.size(); i++) {
    char operand = ' ';
    auto pair = index.find(cleanToken(allWords[i]));

    set<string> currSet = pair == index.end() ? set<string>{} : pair->second;
    if (i == 0) {  // first query of calculation
      finalResult = currSet;
      continue;
    }

    if (ispunct(allWords[i][0])) {  // identifies the selection for given
                                    // secondary query
      operand = allWords[i][0];
    }
    set<string> copy = finalResult;

    switch (operand) {  // choose your query operator
      case '+':
        finalResult.clear();
        set_intersection(copy.begin(), copy.end(), currSet.begin(),
                         currSet.end(),
                         inserter(finalResult, finalResult.end()));

        break;

      case '-':
        finalResult.clear();
        set_difference(copy.begin(), copy.end(), currSet.begin(), currSet.end(),
                       inserter(finalResult, finalResult.end()));
        break;

      default:
        set_union(finalResult.begin(), finalResult.end(), currSet.begin(),
                  currSet.end(), inserter(finalResult, finalResult.end()));
        break;
    }
  }

  return finalResult;
}

void searchEngine(const string& filename) {
  // ifstream infile(filename);
  map<string, string> artists_indices;
  map<string, set<string>> inverted_indices;
  string query = " ";
  set<string> songs;
  set<string> artistsUnique;
  int numSongs, numArtists;
 

  numSongs = buildIndices(filename, inverted_indices, artists_indices);

  if (numSongs == 0){
    cout << "Invalid filename." << endl;
  
  }

  for(pair<string, string> song_artist : artists_indices){
    artistsUnique.insert(song_artist.second);
  }
  numArtists = artistsUnique.size();

  
  int numDistinct = inverted_indices.size();
  cout << "Stand by while building indices..." << endl;
  cout << "Indexed " << numSongs << " songs containing " << numDistinct  << " unique terms and " << numArtists << " artists." << endl;
       
  while (query != ""){    
    
      getline(cin, query);
      numDistinct = inverted_indices.size();
      songs = findQueryMatches(inverted_indices, query);
      cout << "Enter query sentence (press enter to quit): " ;
       if (query == ""){
        numSongs = 0;
        break;
      }

  

      cout << "Found "<< songs.size() << " matching songs" << endl;
      for (string song : songs){
        cout << song << " by " << artists_indices[song] << endl;
      }
  }
  

  if (query == "") {
    cout << "Thank you for searching our Lyrics DB!" << endl;
     
  }
  

}
