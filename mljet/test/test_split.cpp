#include<utils.h>
#include<stdint.h>
#include<iostream>
#include<vector>
using namespace std;
using namespace mljet;
int main(int argc,char *argv[])
{
if(argc==1)
{
cout<<"Usage [test_split string]"<<endl;
return 0;
}
string str(argv[1]);
uint32_t comma_count;
vector<string> strings=split(str,',',comma_count);
cout<<"Comma count : "<<comma_count<<endl;
cout<<"The splits are"<<endl;
for(string s:strings) cout<<"("<<s<<")"<<endl;
return 0;
}