#pragma once
#include<string>
#include<cstdint>
using namespace std;
namespace mljet
{
typedef struct _split_ratio
{
uint8_t part_one_percentage;
string part_one_filename;
uint8_t part_two_percentage;
string part_two_filename;
}split_ratio;
void split_csv(const string &csv_name,int skip_lines,const split_ratio &split_ratio);
}