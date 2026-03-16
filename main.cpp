#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
using namespace std; 

int main(){
    vector<vector<double>> data; 
    string filename; 
    cout<< "Welcome to Alton Su's Feature Selection Algorithm."<<endl; 
    cout<<"Type in the name of the file to test: "<<endl; 
    cin>>filename; 
    ifstream inputFile (filename); 
    if (!inputFile.is_open()){
        cout<< "File could not open. :("; 
        return 1; 
    }
    string line; 
    while (getline(inputFile, line)){
        vector <double> row; 
        istringstream ss(line); 
        double val; 
        while (ss>>val){
            row.push_back(val); 
        }
        if (!row.empty()){
            data.push_back(row); 
        } 
    }

    //seperate row into Labels and Features
    int numInstances= data.size(); 
    int numFeatures= data[0].size()-1; 

    vector<double> labels(numInstances); 
    vector<vector<double>> features(numInstances, vector<double>(numFeatures)); 
    for (int i=0; i<numInstances; i++){
        labels[i]=data[i][0];
        for (int j=0; j<numFeatures; j++){
            features[i][j]=data[i][j]; 
        }
    }

    return 0; 
}

double distance(vector<double>& a, vector<double>& b, int features){
    double sum=0; 
    for(int i=0; i<features; i++){
        double difference= a[i]-b[i]; 
        sum+= difference *difference; 
    }
    return sqrt(sum); 
}

double nnaccuracy(vector<vector<double>>& features,){
    int correct=0; 
    for (int i=0; i<features.size(); i++){
        double bestdistance= distance(features[i], features[i+1], )
    }
}