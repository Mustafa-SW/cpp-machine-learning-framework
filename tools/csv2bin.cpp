#include<ml_utils.h>
#include<cstdint>
#include<vector>
#include<fstream>
#include<sstream>
#include<iostream>
#include<cstdlib>
#include<cstdio>
using namespace std;
int main(int argc,char *argv[])
{
if(argc!=4)
{
cout<<"Usage [csv2bin csv_file bin_file skip_lines]"<<endl;
return 1;
}
string csv_name=argv[1];
string bin_name=argv[2];
int skip_lines=atoi(argv[3]);
ifstream csv_file(csv_name);
if(!csv_file.is_open())
{
cout<<csv_name<<" not found"<<endl;
return 1;
}
FILE *f;
f=fopen(bin_name.c_str(),"wb+");
if(f==nullptr)
{
csv_file.close();
cout<<"Unable to create "<<bin_name<<endl;
return 1;
}
string line;
int i=1;
while(i<=skip_lines)
{
if(!getline(csv_file,line))
{
fclose(f);
csv_file.close();
throw string("Invalid value of skip_lines");
}
i++;
}
uint32_t number_of_dimensions=2;
vector<uint64_t> dimensions(2);
fwrite(&number_of_dimensions,sizeof(uint32_t),1,f);
fwrite(dimensions.data(),sizeof(uint64_t),dimensions.size(),f);
vector<double> v;
uint64_t rows,columns;
vector<double> data;
rows=0;
i=0;
while(getline(csv_file,line))
{
v=split(line,',');
if(rows==0)
{
columns=v.size();
}
fwrite(v.data(),sizeof(double),v.size(),f);
rows++;
}
dimensions[0]=rows;
dimensions[1]=columns;
fseek(f,4,SEEK_SET); // you can replace SEEK_SET with 0
fwrite(dimensions.data(),sizeof(uint64_t),dimensions.size(),f);
fclose(f);
csv_file.close();
cout<<bin_name<<" created";
return 0;
}