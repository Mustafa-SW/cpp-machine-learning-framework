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
vector<NDArray *>layers(neurons_in_layers_vector_size);

size_t number_of_models=neurons_in_layers_vector_size-1;
vector<NDArray *> models(number_of_models);
vector<NDArray *> z(number_of_models);
vector<NDArrayView *> layer_views(number_of_models-1); // Only hidden layers will have layer views

vector<NDArray *> DELTAS(number_of_models);
vector<NDArray *> deltas(number_of_models);
uint64_t number_of_classes=neurons_in_layers[neurons_in_layers_vector_size-1];
NDArray target_y({number_of_classes});
NDArray target_y_hat({number_of_classes});

//load tmdigits.csv into x,target_classes
csv_info dataset_info("tmdigits.csv",1);
uint64_t x_rows=dataset_info.get_rows();
uint64_t x_columns=dataset_info.get_columns();
NDArray x({x_rows,x_columns});
NDArray target_classes({x_rows}); // here target classes is 1d array storing the actual output classes for each of the rows(examples)

ml_utils::from_csv(dataset_info,x,target_classes);
// data loaded in x and target_classes
//populate y from target_classes

NDArray y({x_rows,number_of_classes});
uint64_t y_rows=x_rows;
uint64_t y_columns=number_of_classes;

uint64_t index;
for(index=0;index<x_rows;++index)
{
NDArray::fill(target_y,{0},{number_of_classes-1},0.0);
target_y[target_classes[index]-1]=1.0;
NDArray::copy(y,{index,0},target_y,{0},{number_of_classes-1}); // target_y is used to build y
}

NDArray y_hat({y_rows,y_columns});

// create infra for neural network (required in forward part only)
// models, layers, z, view for layers

// Creating layers

NDArray *nd;

for(index=0;index<neurons_in_layers_vector_size;index++)
{
nd=new NDArray({neurons_in_layers[index]});
layers[index]=nd;
}

// Creating models

for(index=0;index<number_of_models-1;index++)
{
nd=new NDArray({neurons_in_layers[index+1]-1,neurons_in_layers[index]});
models[index]=nd;
}

nd=new NDArray({neurons_in_layers[index+1],neurons_in_layers[index]});
models[index]=nd;               // dimensions of last model will be different


// Creating z vectors

uint64_t number_of_z_vectors=number_of_models;
for(index=0;index<number_of_z_vectors-1;index++)
{
nd=new NDArray({neurons_in_layers[index+1]-1});
z[index]=nd;
}
nd=new NDArray({neurons_in_layers[index+1]}); // dimensions of last z vector will be different
z[index]=nd;

// Creating views for layers

NDArrayView *ndv;
size_t number_of_layer_views=number_of_models-1;

for(index=0;index<number_of_layer_views;index++)
{
ndv=new NDArrayView(*(layers[index+1]),{1},{neurons_in_layers[index+1]-1},false);
layer_views[index]=ndv;
}

/*
No view required for last layer, for future reference
ndv=new NDArrayView(*(layers[index+1]),{0},{neurons_in_layers[index+1]-1},false);
layer_views[index]=ndv;                   // dimensions of last layer view vector will be different
*/ 

// Populate the models 

vector<uint64_t> model_dimensions(2);

for(index=0;index<number_of_models;index++)
{
model_dimensions=models[index]->get_dimensions();
//NDArray::fill_random(*(models[index]),0.0,1.0);
NDArray::fill(*(models[index]),{0,0},{model_dimensions[0]-1,model_dimensions[1]-1},1.0);
}

// Training 

uint64_t cycle_number;
uint64_t x_index;
vector<uint64_t> z_vector_dimensions(2);
uint64_t i;

for(cycle_number=1;cycle_number<=TRAINING_CYCLES;++cycle_number)
{

// forward propagation starts here
for(x_index=0;x_index<x_rows;++x_index)
{
NDArray::copy(*(layers[0]),{0},x,{x_index,0},{x_index,x_columns-1});  // Populate the input layer

for(index=0;index<=neurons_in_layers_vector_size-2;index++)
{
*(z[index])=*(models[index])*(*(layers[index]));

z_vector_dimensions=z[index]->get_dimensions();


NDArray g_z({z_vector_dimensions[0]});
g_z=sigmoid(*(z[index]));

if(index!=neurons_in_layers_vector_size-2) // Not the last layer
{
layers[index+1]->set({0},1.0);    // Set the value of bias neuron
for(i=0;i<z_vector_dimensions[0];i++)
{
layer_views[index]->set({i},g_z[i]);
}
}
else // For the last layer
{
*(layers[index+1])=g_z;
}
}

target_y_hat=*(layers[neurons_in_layers_vector_size-1]);
NDArray::copy(y_hat,{x_index,0},target_y_hat,{0},{number_of_classes-1}); // target_y_hat is used to build y_hat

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
//tmp1=InfixExpression<NDArray*,NDArray*>(&y,'.',&tmp1);

tmp2=1-y;        // for( (1-y) * log(1-y_hat) )
tmp3=1-y_hat;
tmp3=log(tmp3);
tmp3=tmp2.pointwise_product(tmp3);  
//tmp3=InfixExpression<NDArray*,NDArray*>(&tmp2,'.',&tmp3);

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