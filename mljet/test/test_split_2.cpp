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
vector<double> doubles=split(str,',');
cout<<"The splits are"<<endl;
for(double x:doubles) cout<<"("<<x<<")"<<endl;
return 0;
}