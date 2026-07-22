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
if(argc!=5)
{
cout<<"Usage"<<endl; 
cout<<"one_hot_encoder source_csv target_csv skip_lines \"column-names:title_1,title_2,...\""<<endl;
cout<<"or"<<endl;
cout<<"one_hot_encoder source_csv target_csv skip_lines \"column-numbers:2,3,...\""<<endl;
cout<<"First column should be denoted by 1"<<endl;
return 1;
}

string columns=argv[4];
/*1) get position of : or check if it starts with column-names or column-numbers
	if not, story ends
2) get the rest of the string and split it
*/

size_t pos=columns.find(':');
if(pos==string::npos)
{
cout<<"Last argument is invalid"<<endl;
cout<<"Usage"<<endl; 
cout<<"one_hot_encoder source_csv target_csv skip_lines \"column-names:title_1,title_2,...\""<<endl;
cout<<"or"<<endl; 
cout<<"one_hot_encoder source_csv target_csv skip_lines \"column-numbers:2,3,...\""<<endl;
cout<<"First column should be denoted by 1"<<endl;
return 1;
}
string prefix=columns.substr(0,pos); 
if((prefix!="column-names" && prefix!="column-numbers") || columns.length()==pos+1)
{
cout<<"Last argument is invalid"<<endl;
cout<<"Usage"<<endl; 
cout<<"one_hot_encoder source_csv target_csv skip_lines \"column-names:title_1,title_2,...\""<<endl;
cout<<"or"<<endl;
cout<<"one_hot_encoder source_csv target_csv skip_lines \"column-numbers:2,3,...\""<<endl;
cout<<"First column should be denoted by 1"<<endl;
return 1;
}
int skip_lines=std::stoi(argv[3]);
if(skip_lines==0)
{
if(prefix=="column-names")
{
cout<<"Last argument is invalid"<<endl;
cout<<"Usage"<<endl; 
cout<<"one_hot_encoder source_csv target_csv skip_lines \"column-names:title_1,title_2,...\""<<endl;
cout<<"or"<<endl; 
cout<<"one_hot_encoder source_csv target_csv skip_lines \"column-numbers:2,3,...\""<<endl;
cout<<"First column should be denoted by 1"<<endl; 
cout<<"If skip_lines is zero then last argument should start with column-numbers"<<endl;
return 1;
}
} // if ends
// skip lines may be or may not be zero
// if skip lines is zero, column-numbers is there
// and not column-names 
uint8_t is_prefix_column_numbers=(prefix=="column-numbers");
string columns_to_encode=columns.substr(pos+1);
uint32_t comma_count; 
vector<string> column_header_parts=split(columns_to_encode,',',comma_count);
unordered_set<string> column_header_parts_set;
for(auto &str:column_header_parts)
{
trim(str);
if(str.length()==0)
{
cout<<"Last argument is invalid"<<endl;
cout<<"Usage"<<endl; 
cout<<"one_hot_encoder source_csv target_csv skip_lines \"column-names:title_1,title_2,...\""<<endl;
cout<<"or"<<endl; 
cout<<"one_hot_encoder source_csv target_csv skip_lines \"column-numbers:2,3,...\""<<endl;
cout<<"First column should be denoted by 1"<<endl;
return 1;
}
else
{
if(is_prefix_column_numbers)
{
if(stoi(str)==0)
{
cout<<"Last argument is invalid, column numbers should be positive numbers"<<endl;
cout<<"Usage"<<endl; 
cout<<"one_hot_encoder source_csv target_csv skip_lines \"column-names:title_1,title_2,...\""<<endl;
cout<<"or"<<endl;
cout<<"one_hot_encoder source_csv target_csv skip_lines \"column-numbers:2,3,...\""<<endl;
cout<<"First column should be denoted by 1"<<endl;
return 1;
}
for(auto ch:str)
{
if(ch<48 || ch>57)
{
cout<<"Last argument is invalid, column numbers should be positive numbers"<<endl;
cout<<"Usage"<<endl; 
cout<<"one_hot_encoder source_csv target_csv skip_lines \"column-names:title_1,title_2,...\""<<endl;
cout<<"or"<<endl; 
cout<<"one_hot_encoder source_csv target_csv skip_lines \"column-numbers:2,3,...\""<<endl;
cout<<"First column should be denoted by 1"<<endl;
return 1;
}
} // for ends
} // if prefix is column numbers ends
} // else ends
// put the str in unordered set
column_header_parts_set.insert(str);
} // for on column header parts ends 


if(column_header_parts.size()!=column_header_parts_set.size())
{
if(is_prefix_column_numbers)
{
cout<<"Last argument is invalid, column numbers are repeating"<<endl;
}
else
{
cout<<"Last argument is invalid, column names are repeating"<<endl;
}
cout<<"Usage"<<endl; 
cout<<"one_hot_encoder source_csv target_csv skip_lines \"column-names:title_1,title_2,...\""<<endl;
cout<<"or"<<endl; 
cout<<"one_hot_encoder source_csv target_csv skip_lines \"column-numbers:2,3,...\""<<endl;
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
x=1;
while(x<=skip_lines && getline(source_file,line))
{
if(!is_prefix_column_numbers && x==skip_lines) source_csv_column_names=split(line,',',comma_count);
++x;
}

if(x<=skip_lines)
{
source_file.close(); 
cout<<"Not enough data in "<<source_csv<<" to process"<<endl;
return 1;
}

set<uint32_t> indexes_of_columns_to_encode;
long file_pos;

if(source_csv_column_names.size()>0)
{
uint32_t i; 
for(auto &entry:source_csv_column_names) trim(entry);


for(auto &setEntry:column_header_parts_set)
{
bool found=false;
i=0;
for(auto str:source_csv_column_names)
{
if(setEntry==str)
{
found=true;
break;
}
i++;
}

if(!found)
{
source_file.close(); 
cout<<"Column name : "<<setEntry<<" missing in "<<source_csv<<endl;
return 1;
}
else
{
indexes_of_columns_to_encode.insert(i);
}
}
}
else
{
// verify if column numbers specified is correct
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
indexes_of_columns_to_encode.insert(num-1);
}
}
}
size_t size=indexes_of_columns_to_encode.size();
vector<set<string>> column_data_sets(size);
vector<string> data_vector;
int cidx;
while(getline(source_file,line))
{
data_vector=split(line,',',comma_count);
cidx=0;
for(auto ci:indexes_of_columns_to_encode)
{
trim(data_vector[ci]);
column_data_sets[cidx++].insert(data_vector[ci]);
}
}
vector<vector<string>> base_encoded_values; vector<unordered_map<string,int>> vector_of_unordered_maps;
int ji=0;
for(auto data_set:column_data_sets)
{
base_encoded_values.push_back(vector<string>(data_set.size()));
unordered_map<string,int> tmp_map;
int fi=0;
for(auto data_set_str:data_set)
{
base_encoded_values[ji][fi]="0";
tmp_map.insert({data_set_str,fi});
fi++;
}
vector_of_unordered_maps.push_back(tmp_map);
ji++;
}
string target_csv=argv[2];
ofstream target_file(target_csv,ios::binary);
if(!target_file.is_open())
{
cout<<"Unable to create "<<target_csv<<endl;
source_file.close();
return 1;
}
if(!is_prefix_column_numbers)
{
int ji;
vector<string> new_column_names;
ji=0; for(int rr=0;rr<source_csv_column_names.size();++rr)
{
auto str=source_csv_column_names[rr];
bool found=false;
for(auto jiii:indexes_of_columns_to_encode)
{
if(rr==jiii)
{
found=true;
// to encode
for(auto ccccc:column_data_sets[ji])
{
new_column_names.push_back(str+string("_")+ccccc);
}
ji++;
}
}
if(!found)
{
new_column_names.push_back(str);
}
}
int i;
for(i=0;i<new_column_names.size()-1;++i)
{
target_file<<new_column_names[i]<<",";
}
target_file<<new_column_names[i]<<"\n";
} // has column names
source_file.clear();
source_file.seekg(0);
x=1;
while(x<=skip_lines && getline(source_file,line))
{
if(!is_prefix_column_numbers && x==skip_lines) source_csv_column_names=split(line,',',comma_count);
++x;
}
vector<string> data_line;
int di;
int rirx;
while(getline(source_file,line))
{
data_line=split(line,',',comma_count);
int dixi=0;
for(di=0;di<data_line.size();++di)
{
trim(data_line[di]); if(indexes_of_columns_to_encode.find(di)==indexes_of_columns_to_encode.end())
{
target_file<<data_line[di];
}
else
{
rirx=vector_of_unordered_maps[dixi][data_line[di]];
base_encoded_values[dixi][rirx]="1"; for(int mui=0;mui<base_encoded_values[dixi].size();mui++)
{
target_file<<base_encoded_values[dixi][mui];
if(mui<base_encoded_values[dixi].size()-1)
{
target_file<<",";
}
}
base_encoded_values[dixi][rirx]="0";
dixi++;
}
if(di<data_line.size()-1)
{
target_file<<",";
}
else
{
target_file<<"\n";
}
}
}
target_file.close();
source_file.close();
return 0;
}