// multiclass classification using neural network
#include<ml_utils.h>
#include<ndarray.h>
#include<ndarray_view.h>
#include<ndarray_transposed_view.h>
#include<csv_info.h>
#include<cstdint>
#include<iostream>
#include<vector>
#define TRAINING_CYCLES 10
using namespace std;
int main()
{
vector<uint32_t> neurons_in_layers={401,15,5,25,10};
size_t neurons_in_layers_vector_size=neurons_in_layers.size();
size_t number_of_models=neurons_in_layers_vector_size-1;
size_t number_of_z_vectors=number_of_models;
size_t number_layer_views=number_of_z_vectors;
uint64_t index;
// setting up model dimensions
vector<pair<uint32_t,uint32_t>> model_dimensions(number_of_models);

for(index=0;index<number_of_models;++index)
{
if(index<number_of_models-1)
{
model_dimensions[index]=pair<uint32_t,uint32_t>(neurons_in_layers[index+1]-1,neurons_in_layers[index]);
}
else
{
model_dimensions[index]=pair<uint32_t,uint32_t>(neurons_in_layers[index+1],neurons_in_layers[index]);
}
}

size_t number_of_layer_views=neurons_in_layers_vector_size-1;
// setting up z dimensions

vector<uint64_t> z_dimensions(number_of_z_vectors);
for(index=0;index<number_of_z_vectors;++index)
{
if(index<number_of_z_vectors-1)
{
z_dimensions[index]=neurons_in_layers[index+1]-1;
}
else
{
z_dimensions[index]=neurons_in_layers[index+1];
}
}

vector<pair<uint64_t,uint64_t>> layer_views_from_to_range(number_of_layer_views);
for(index=0;index<number_of_layer_views;++index)
{
if(index<number_of_layer_views-1)
{
layer_views_from_to_range[index]=pair<uint64_t,uint64_t>(1,neurons_in_layers[index+1]-1);
}
else
{
layer_views_from_to_range[index]=pair<uint64_t,uint64_t>(0,neurons_in_layers[index+1]-1);
}
}
vector<NDArray *> layers(neurons_in_layers_vector_size);
vector<NDArray *> models(number_of_models);
vector<NDArray *> z(number_of_models);
vector<NDArrayView *> layer_views(number_of_layer_views);
for(index=0;index<neurons_in_layers_vector_size;++index)
{
layers[index]=new NDArray({neurons_in_layers[index]});
}
for(index=0;index<number_of_models;++index)
{
auto dimension_pair=model_dimensions[index];
models[index]=new NDArray({dimension_pair.first,dimension_pair.second});
}
for(index=0;index<number_of_z_vectors;++index)
{
z[index]=new NDArray({z_dimensions[index]});
}
for(index=0;index<number_of_layer_views;++index)
{
auto from_to_range_pair=layer_views_from_to_range[index];
layer_views[index]=new NDArrayView(*(layers[index+1]),{from_to_range_pair.first},{from_to_range_pair.second},false);
}

//vector<NDArray *> DELTAS(number_of_models);
//vector<NDArray *> deltas(number_of_models);

uint64_t number_of_classes=neurons_in_layers[neurons_in_layers_vector_size-1];
NDArray target_y({number_of_classes});
//load tmdigits.csv into x,target_classes
csv_info dataset_info("tmdigits.csv",1);
uint64_t x_rows=dataset_info.get_rows();
uint64_t x_columns=dataset_info.get_columns();
NDArray x({x_rows,x_columns});
NDArray target_classes({x_rows});
ml_utils::from_csv(dataset_info,x,target_classes);
// data loaded in x and target_classes
//populate y from target_classes
NDArray y({x_rows,number_of_classes});
uint64_t y_rows=x_rows;
uint64_t y_columns=number_of_classes;

for(index=0;index<x_rows;++index)
{
NDArray::fill(target_y,{0},{number_of_classes-1},0.0);
target_y[target_classes[index]-1]=1.0;
NDArray::copy(y,{index,0},target_y,{0},{number_of_classes-1});
}

NDArray y_hat({x_rows,number_of_classes});

// Populate the models

for(index=0;index<number_of_models;index++)
{
auto dimension_pair=model_dimensions[index];
//NDArray::fill_random(*(models[index]),0.0,1.0);
NDArray::fill(*(models[index]),{0,0},{dimension_pair.first-1,dimension_pair.second-1},1.0);
}

// Training 

uint64_t cycle_number;
uint64_t x_index;

for(cycle_number=1;cycle_number<=TRAINING_CYCLES;++cycle_number)
{
for(x_index=0;x_index<x_rows;++x_index)
{
// forward propagation starts here

// Populate the input layer
NDArray::copy(*(layers[0]),{0},x,{x_index,0},{x_index,x_columns-1});  

// Calculate z and g_z
for(index=0;index<neurons_in_layers_vector_size-1;index++)
{
*(z[index])=*(models[index])*(*(layers[index]));

NDArray g_z({z_dimensions[index]});
g_z=sigmoid(*(z[index]));


if(index<number_of_layer_views-1) // Not the last layer
{
layers[index+1]->set({0},1.0);  // Set the value of bias neuron 
}   

for(uint64_t i=0;i<z_dimensions[index];i++) // operator= can be written in ndarray_view with argument ndarray
{
layer_views[index]->set({i},g_z[i]);
}
}

// Place the last layer in y_hat

NDArray::copy(y_hat,{x_index,0},*(layers[neurons_in_layers_vector_size-1]),{0},{number_of_classes-1}); // last_layer is used to build y_hat
}
// forward propagation ends here

// Calculating cost
NDArray tmp1({y_rows,y_columns});
NDArray tmp2({y_rows,y_columns});
NDArray tmp3({y_rows,y_columns});
NDArray tmp4({y_rows,y_columns});
double y_sum;
double model_sum;
double regularisation_factor=0.0001;
double cost;

tmp1=log(y_hat); // for( y * log(y_hat) )
tmp1=y.pointwise_product(tmp1);

tmp2=1-y;        // for( (1-y) * log(1-y_hat) )
tmp3=1-y_hat;
tmp3=log(tmp3);
tmp3=tmp2.pointwise_product(tmp3);  

tmp4=tmp1+tmp3; // for ( (y * log(y_hat) + ((1-y)* log(1-y_hat)) )

y_sum=tmp4.sum();
y_sum*=(-1/y_rows);

// Now calculating sum of models

model_sum=0;

for(index=0;index<number_of_models;index++)
{
model_sum+=models[index]->sum();
}
model_sum*=(regularisation_factor/(2*y_rows));

cost=y_sum+model_sum;
if(cycle_number==1) cout<<cost<<endl;
}

return 0;
}