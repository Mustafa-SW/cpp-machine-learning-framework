#include<unordered_map>
#include<iostream>
#include<set>
#include<cstdint>
#include<fstream>
#include<string>
#include<filesystem>
#include<vector>
#include<utils.h>
#include<unordered_set>
using namespace std;
using namespace mljet;
int main(int argc,char *argv[])
{
if(argc!=4)
{
cout<<"Usage"<<endl;
cout<<"column_cutter source_csv target_csv \"column-numbers:2,3,...\""<<endl;
cout<<"First column should be denoted by 1"<<endl;
return 1;
}
string columns=argv[3];
size_t pos=columns.find(':');
if(pos==string::npos)
{
cout<<"Last argument is invalid"<<endl;
cout<<"Usage"<<endl;
cout<<"column_cutter source_csv target_csv \"column-numbers:2,3,...\""<<endl;
cout<<"First column should be denoted by 1"<<endl;
return 1;
}
string prefix=columns.substr(0,pos);
if((prefix!="column-numbers") || columns.length()==pos+1)
{
cout<<"Last argument is invalid"<<endl;
cout<<"Usage"<<endl;
cout<<"column_cutter source_csv target_csv \"column-numbers:2,3,...\""<<endl;
cout<<"First column should be denoted by 1"<<endl;
return 1;
}
string columns_to_cut=columns.substr(pos+1);
uint32_t comma_count;
vector<string> column_header_parts=split(columns_to_cut,',',comma_count);
unordered_set<string> column_header_parts_set;
for(auto &str:column_header_parts)
{
trim(str);
if(str.length()==0)
{
cout<<"Last argument is invalid"<<endl;
cout<<"Usage"<<endl;
cout<<"column_cutter source_csv target_csv \"column-numbers:2,3,...\""<<endl;
cout<<"First column should be denoted by 1"<<endl;
return 1;
}
else
{
if(stoi(str)==0)
{
cout<<"Last argument is invalid, column numbers should be positive numbers"<<endl;
cout<<"Usage"<<endl;
cout<<"column_cutter source_csv target_csv \"column-numbers:2,3,...\""<<endl;
cout<<"First column should be denoted by 1"<<endl;
return 1;
}
for(auto ch:str)
{
if(ch<48 || ch>57)
{
cout<<"Last argument is invalid, column numbers should be positive numbers"<<endl;
cout<<"Usage"<<endl;
cout<<"column_cutter source_csv target_csv \"column-numbers:2,3,...\""<<endl;
cout<<"First column should be denoted by 1"<<endl;
return 1;
}
} // for ends
} // else ends
// put the str in unordered set
column_header_parts_set.insert(str);
} // for on column header parts ends
if(column_header_parts.size()!=column_header_parts_set.size())
{
cout<<"Last argument is invalid, column numbers are repeating"<<endl;
cout<<"Usage"<<endl;
cout<<"column_cutter source_csv target_csv \"column-numbers:2,3,...\""<<endl;
cout<<"First column should be denoted by 1"<<endl;
return 1;
}
string source_csv=argv[1];
if(!std::filesystem::exists(source_csv))
{
cout<<source_csv<<" not found"<<endl;
return 1;
}
ifstream source_file(source_csv,ios::binary);
if(!source_file.is_open())
{
cout<<"Unable to open "<<source_csv<<endl;
return 1;
}
string line;
int x;
vector<string> source_csv_column_names;
set<uint32_t> indexes_of_columns_to_cut;
long file_pos;
file_pos=source_file.tellg();
if(!getline(source_file,line))
{
source_file.close();
cout<<"Not enough data in "<<source_csv<<" to process"<<endl;
return 1;
}
source_file.seekg(file_pos);
auto number_of_columns_in_source_csv=split(line,',',comma_count).size();
uint32_t num;
for(auto entry:column_header_parts)
{
num=stoi(entry);
if(num>number_of_columns_in_source_csv)
{
source_file.close();
cout<<"Column number : "<<entry<<" missing in "<<source_csv<<endl;
return 1;
}
else
{
indexes_of_columns_to_cut.insert(num-1);
}
}
size_t size=indexes_of_columns_to_cut.size();
vector<int> indexes_of_columns_to_keep;
int i,j;
for(i=0;i<number_of_columns_in_source_csv;++i)
{
if(indexes_of_columns_to_cut.find(i)==indexes_of_columns_to_cut.end())
{
indexes_of_columns_to_keep.push_back(i);
}
}
string target_csv=argv[2];
ofstream target_file(target_csv,ios::binary);
if(!target_file.is_open())
{
cout<<"Unable to create "<<target_csv<<endl;
source_file.close();
return 1;
}
if(indexes_of_columns_to_keep.size()>0)
{
while(getline(source_file,line))
{
auto data=split(line,',',comma_count);
for(j=0;j<indexes_of_columns_to_keep.size()-1;++j)
{
target_file<<data[indexes_of_columns_to_keep[j]]<<",";
}
target_file<<data[indexes_of_columns_to_keep[j]]<<"\n";
}
}
target_file.close();
source_file.close();
// yet to be completed
return 0;
}