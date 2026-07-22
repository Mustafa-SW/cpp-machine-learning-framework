#include<utils.h>
#include<iostream>
using namespace std;
using namespace mljet;
int main()
{
string j=" Pankaj Gupta ";
trim(j);
cout<<j.length()<<endl;
cout<<"("<<j<<")"<<endl;
j="\n\n Gopal Sharma \n \r \n \r ";
trim(j);
cout<<"("<<j<<")"<<endl;
return 0;
}