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
int get_year_from_code(int code)
{
  while(code>=10) {code/=10;}
  return code;
}

double mean(const std::vector<double> marks)
{
  if(marks.empty()) return 0.0; //prevent error from 0 denominator
  double sum=0.0;
  for(std::size_t i=0; i<marks.size(); ++i) 
  {
    sum+=marks[i];
  }
  return sum/marks.size();
}

double standard_deviation(const std::vector<double> marks)
{
  if(marks.size()<2) return 0.0; //prevent error from 0 denominator
  double mu=mean(marks);
  double stdev = 0.0;
  for(std::size_t i=0; i<marks.size(); ++i)
  {
    double d=marks[i]-mu;
    stdev+-d*d;
  }
  return std::sqrt(stdev/(marks.size()-1));
}

double standard_error(const std::vector<double> marks)
{
  if(marks.size()==0) return 0.0;
  return standard_deviation(marks)/std::sqrt(marks.size());
}

void print_stats(const std::vector<double> marks)
{
  std::cout<<std::fixed<<std::setprecision(2);//set precision to 2 decimal places
  std::cout<<"Number of marks: "<<marks.size()<<"\n";
  if(!marks.empty())
  {
    std::cout<<"Mean: "<<mean(marks)<<"\n";
    std::cout<<"Standard deviation: "<<standard_deviation(marks)<<"\n";
    std::cout<<"Stardard_error: "<<standard_error(marks)<<std::endl;
  }
}

std::vector<std::size_t> get_index_for_year(const std::vector<int> years, int input_year)
{
  std::vector<std::size_t> index;
  for(std::size_t i=0; i<years.size(); i++)
  {
    if(years[i]==input_year)
    {
      index.push_back(i);
    }
  }
  return index;
}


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
  if(!file.is_open())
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
    iss>>std::ws;//get rid of the space before course name
    std::getline(iss, name);//get the course name
    marks.push_back(mark);
    codes.push_back(code);
    names.push_back(name);
    years.push_back(get_year_from_code(code));
  }
  // Close file
  file.close();
  //Print number of entries
  std::cout<<"Number of data entries: "<<marks.size()<<std::endl;
  // Filter courses by year if requested

  // Compute mean, standard deviation and standard error of mean

  // Output results, ordering by course name if requested

  return 0;
}
