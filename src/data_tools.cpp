#include<data_tools.h>
#include<iostream>
#include<utils.h>
#include<fstream>
#include<random>
#include<chrono>
#include<numeric>
#include<unordered_set>
using namespace std;
namespace mljet
{
void split_csv(const string &csv_name,int skip_lines,const split_ratio &split_ratio)
{
ifstream file(csv_name,ios::binary);
if(!file.is_open())
{
throw invalid_argument(string("Unable to open file : ")+csv_name);
}
ofstream part_one_file(split_ratio.part_one_filename);
if(!part_one_file.is_open())
{
file.close();
throw invalid_argument(string("Unable to create : ")+split_ratio.part_one_filename);
}
ofstream part_two_file(split_ratio.part_two_filename);
if(!part_two_file.is_open())
{
file.close();
part_two_file.close();
throw invalid_argument(string("Unable to create : ")+split_ratio.part_two_filename);
}
string line;
for(int x=1;x<=skip_lines;x++)
{
if(!getline(file,line)) break;
}
long pos=file.tellg();
uint64_t number_of_lines;
number_of_lines=0;
while(getline(file,line)) number_of_lines++;
file.clear();
file.seekg(pos,std::ios::beg);
uint64_t part_one_lines_count=(uint64_t)((split_ratio.part_one_percentage*number_of_lines)/100);
uint64_t part_two_lines_count=(uint64_t)((split_ratio.part_two_percentage*number_of_lines)/100);
auto seed=std::chrono::system_clock::now().time_since_epoch().count();
mt19937 engine(seed);
uniform_int_distribution<uint64_t> d(1,number_of_lines);
unordered_set<uint64_t> s;
uint64_t random_number;
while(s.size()!=part_one_lines_count)
{
random_number=d(engine);
s.insert(random_number);
}
file.clear();
file.seekg(0,ios::beg);
for(int i=1;i<=skip_lines;i++)
{
getline(file,line);
trim(line);
part_one_file<<line<<"\n";
part_two_file<<line<<"\n";
}
uint64_t ln=1;
uint64_t number_of_lines_written_in_part_one=0;
uint64_t number_of_lines_written_in_part_two=0;
while((number_of_lines_written_in_part_one<part_one_lines_count ||
number_of_lines_written_in_part_two<part_two_lines_count) &&
getline(file,line))
{
trim(line);
if(s.find(ln)!=s.end()) // is part of set
{
number_of_lines_written_in_part_one++;
part_one_file<<line<<"\n";
}
else // is not part of set
{
if(number_of_lines_written_in_part_two<part_two_lines_count)
{
number_of_lines_written_in_part_two++;
part_two_file<<line<<"\n";
}
}
ln++;
}
part_one_file.close();
part_two_file.close();
file.close();
}
} // namespace ends