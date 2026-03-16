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

double distance(vector<double>& a, vector<double>& b, vector<int>& featuresubset){
    double sum=0; 
    for(int f:featuresubset){ 
        double difference= a[f]-b[f]; 
        sum+= difference *difference; 
    }
    return sqrt(sum); 
}

double nnaccuracy(vector<vector<double>>& features, vector<double>& label, vector<int>& featureSubset){
    int correct=0; 
    for (int i=0; i<features.size(); i++){
        double shortestDistance=1e18; 
        int bestLabel=0; // label between 1 and 2 so 0 is safe
        for (int j=0; j<features.size(); j++){
            if(i==j) continue; //do not compare the same features
            double dist= distance(features[i], features[j], featureSubset); 
            if(dist<shortestDistance){
                shortestDistance=dist; 
                bestLabel=label[j]; 
            }
        }
        if (bestLabel==label[i]) correct++; 
    }
    return (double)correct/(features.size())*100.0; 
}