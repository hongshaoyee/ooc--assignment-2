// PHYS30762 Object-oriented programming in C++
// Assignment 2
// Hansheng Ye 2026 Feb 10th
// Program to compute mean, standard deviation and standard
// error of the a set of courses. Data is read from file

#include<iostream>
#include<iomanip>
#include<fstream>
#include<cmath>
#include<string>
#include<vector>
#include<sstream>
// Functions to compute mean, standard deviation or for other tasks.

// Main function

int main()
{
  // Define variables
  std::string filename;
  std::vector<double> marks;
  std::vector<int> codes;
  std::vector<int> years;
  std::vector<std::string> names;

  // Open file
  std::ifstream file("course_marks.dat"); //reading file
  if (!file.is_open())
  {
    std::cerr<<"File could not be opened"<<std::endl; //exit if file error
    return 1;
  }
  // Read data from file
  std::string line;
  while(std::getline(file, line))
  {
    if(line.empty()) continue; //skip empty lines
    std::istringstream iss(line);
    double mark{};
    int code{};
    std::string name;
    if(!(iss>>mark>>code)) continue;//skip error lines
    std::getline(iss, name);//get the course name
    marks.push_back(mark);
    codes.push_back(code);
    names.push_back(name);
  }
  // Close file
  file.close();
  // Filter courses by year if requested

  // Compute mean, standard deviation and standard error of mean

  // Output results, ordering by course name if requested

  return 0;
}
