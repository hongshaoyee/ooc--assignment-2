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
#include<iterator>
#include<algorithm>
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
    stdev+=d*d;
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

std::vector<std::size_t> all_index(std::size_t n)
{
  std::vector<std::size_t> index;
  for (std::size_t i=0; i<n; i++)
  {
    index.push_back(i);
  }
  return index;
}

std::vector<double> get_mark_from_index(const std::vector<double> marks, const std::vector<std::size_t> index)
{
  std::vector<double> marks_from_index;
  for (std::size_t i=0; i<index.size(); i++)
  {
    marks_from_index.push_back(marks[i]);
  }
  return marks_from_index;
}

void print_marks(std::vector<double> marks)
{
  std::vector<double>::iterator mark_begin=marks.begin();
  std::vector<double>::iterator mark_end=marks.end();
  for(std::vector<double>::iterator mark_iterator=mark_begin; mark_iterator!=mark_end; ++mark_iterator)
  {
    std::cout<<*mark_iterator<<" ";
  }
  std::cout << "\n";
}

void print_list_by_index(const std::vector<std::size_t> index,
  const std::vector<double> marks, const std::vector<int> codes,
  const std::vector<int> years, const std::vector<std::string> names)
{
  std::cout << "Mark   Code   Year  Course\n";
  for(std::size_t i=0; i<index.size(); i++)
  {
    std::size_t k = index[i];
    std::cout<<std::setw(5)<<marks[k]<<"  "
    <<std::setw(5)<<codes[k]<< "   "
    <<std::setw(2)<<years[k]<<"   "
    <<names[k]<<"\n";
  }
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
  char year_filter{'n'}; //whether filter by year or not
  int input_year{};
  char course_filter{'n'};
  std::vector<size_t> index_all;
  std::vector<double> marks_filtered_by_year;  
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
    std::istringstream iss(line); //put a line in a stringstream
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
  //Print marks list and compute mean, standard deviation and standard error of mean
  print_stats(marks); 
  print_marks(marks);
  // Filter courses by year if requested
  while(true)
  {
    std::cout<<"Do you want to filter courses by year? y/n ";
    std::cin>>year_filter;
    if (year_filter=='y'||year_filter=='n') break;
  }
  if(year_filter=='y')
  {
    while(true)
    {
      std::cout<<"Enter a year you want to filter: 1/2/3/4 ";
      std::cin>>input_year; 
      if(std::cin.fail())
      {
        std::cin.clear();
        std::cin.ignore();
        std::cout<<"Invalid input. Please enter 1, 2, 3, 4.\n";
      }
      if(input_year==1||input_year==2||input_year==3||input_year==4) break;
      std::cout<<"Please enter 1, 2, 3 or 4.\n";
    }
    marks_filtered_by_year=get_mark_from_index(marks, get_index_for_year(years, input_year));
    print_stats(marks_filtered_by_year);
    print_marks(marks_filtered_by_year);
  }
  // ordering by course name if requested
  while(true)
  {
    std::cout<<"Do you want to filter courses by course name? y/n ";
    std::cin>>course_filter;
    if (course_filter=='y'||course_filter=='n') break;
  } 
  if(course_filter=='y')
  {
    index_all=all_index(marks.size());
    std::sort(index_all.begin(), index_all.end(), [&names](std::size_t a, std::size_t b)
    {return names[a]<names[b];});//sort the index by course name alphabetically
    print_list_by_index(index_all, marks, codes, years, names);
  }

  return 0;
}
