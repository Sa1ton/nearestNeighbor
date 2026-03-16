#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std; 


double distance(vector<double>&, vector<double>&, vector<int>&); 
double leave_one_out_cross_validation(vector<vector<double>>&, vector<double>&, vector<int>&); 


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
            features[i][j]=data[i][j+1]; 
        }
    }
    int algorithm; 
    cout<<"Type the number of the algorithm you want to run. "<<endl; 
    cout<<"1)Forward Selection"<<endl<<"2)Backward Elimination"<<endl; 
    cin>>algorithm; 
    if (algorithm==1){ //forward selection
        cout<<"This data set has "<<numFeatures<<", with "<< numInstances<<" instances."<<endl;
        vector<int>allFeatures; 
        for (int i=0; i<numFeatures; i++){
            allFeatures.push_back(i); 
        } 
        cout<<"Running nearest neighbor with all "<<numFeatures<<" features, using leaving one out evaluation, I get an accuracy of"; 
        cout<<leave_one_out_cross_validation(features, labels, allFeatures)<<"%"<<endl; 
        vector<int> current_Set_of_Features; 
        vector<int> bestSubset; 
        double bestOverallAccuracy=0; 
        for(int level=0; level<numFeatures; level++){
            int bestFeature=0; 
            double best_so_far_accuracy=0; 
            for(int i=1; i<=numFeatures; i++){
                if(find(current_Set_of_Features.begin(), current_Set_of_Features.end(),i)!=current_Set_of_Features.end()){ //only consider adding this feature if it was not already added
                    continue;
                }
                vector<int> subset=current_Set_of_Features; 
                subset.push_back(i); 
                double accuracy= leave_one_out_cross_validation(features, labels, subset);
                cout<<"Using Feature(s) {"; 
                for(int s=0; s<subset.size(); s++){
                    cout<<subset[s]<<" "; 
                }
                cout<< "} accuracy is "<< accuracy<< "%"<<endl; 
                if (accuracy>best_so_far_accuracy){
                    best_so_far_accuracy=accuracy; 
                    bestFeature=i; 
                }
            }

            current_Set_of_Features.push_back(bestFeature); 
            if(best_so_far_accuracy>bestOverallAccuracy){
                bestOverallAccuracy=best_so_far_accuracy; 
                bestSubset=current_Set_of_Features; 
            }
            cout<<"Feature set{"; 
            for(int i=0; i<current_Set_of_Features.size(); i++){
                cout<<current_Set_of_Features[i]<<" "; 
            }
            cout<<"} was best, accuracy is "<<best_so_far_accuracy<<endl; 
        }
        cout<<"Finished search!! The best feature set is {"; 
        for(int i=0; i<bestSubset.size(); i++){
                cout<<bestSubset[i]<<" "; 
        }
        cout<<"}, which has an accuracy of "<<bestOverallAccuracy<<"%"<<endl; 
    }
    else if(algorithm ==2){

    }
    else {
        cout<<"invalid number"<<endl; 
        return 0; 
    }


    return 0; 
}

double distance(vector<double>& row1, vector<double>& row2, vector<int>& featuresubset){
    double sum=0; 
    for(int i=0; i<featuresubset.size(); i++){ 
        double difference= row1[featuresubset[i]]-row2[featuresubset[i]]; 
        sum+= difference *difference; 
    }
    return sqrt(sum); 
}

double leave_one_out_cross_validation(vector<vector<double>>&row, vector<double>& label, vector<int>& featureSubset){
    int correct=0; 
    for (int i=0; i<row.size(); i++){
        double shortestDistance=1e18; 
        int bestLabel=0; // label between 1 and 2 so 0 is safe
        for (int j=0; j<row.size(); j++){
            if(i==j) continue; //do not compare the same row
            double dist= distance(row[i], row[j], featureSubset); 
            if(dist<shortestDistance){
                shortestDistance=dist; 
                bestLabel=label[j];  
            }
        }
        if (bestLabel==label[i]) correct++; //validate if label is correct
    }
    return (double)correct/(row.size())*100.0; 
}



