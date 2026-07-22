#pragma once
#include<cstdint>
#include<vector>
#include<ndarray.h>
using namespace std;
class NDArray; // important forward declaration
class NDArrayView
{
private:
NDArray *ndArray;
vector<uint64_t> from;
vector<uint64_t> to;
bool is_read_only;
vector<uint64_t> dimensions;
vector<uint64_t> base_indices;
uint64_t rows_in_a_matrix;
uint64_t columns_in_a_matrix;
public:
NDArrayView(NDArray &ndArray,const vector<uint64_t> &from,const vector<uint64_t> &to,bool is_read_only);
uint64_t get_index(const vector<uint64_t> &indices);
void set(const vector<uint64_t> &indices,double value);
double get(const vector<uint64_t> &indices);
};