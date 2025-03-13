#pragma once
#include <iostream>
#include <cstdlib>
#include<cmath>
#include <string>
#include <fstream>
#include <sstream>
using namespace std;

class NN
{
public:
	int n_input, n_hidden, n_layer, n_output;
	const float euler = 2.71828;
	float* i_neuron, * o_neuron;
	float** h_neuron, ** ih_weight, ** ho_weight;
	float*** hh_weight;

	NN(int n_i, int n_h, int n_l, int n_o) {
		if (n_i < 1 || n_h < 1 || n_l < 1 || n_o < 1) {
			cout << "Parameter is invalid" << endl;
			exit(0);
		}

		n_input = n_i;
		n_hidden = n_h;
		n_layer = n_l;
		n_output = n_o;

		i_neuron = new float[n_input];
		for (int i = 0; i < n_input; i++) {
			i_neuron[i] = 0.0;
		}

		h_neuron = new float* [n_layer];
		for (int i = 0; i < n_layer; i++) {
			h_neuron[i] = new float[n_hidden];
		}
		for (int i = 0; i < n_layer; i++) {
			for (int k = 0; k < n_hidden; k++) {
				h_neuron[i][k] = 0.0;
			}
		}

		o_neuron = new float[n_output];
		for (int i = 0; i < n_output; i++) {
			o_neuron[i] = 0.0;
		}

		ih_weight = new float* [n_input];
		for (int i = 0; i < n_input; i++) {
			ih_weight[i] = new float[n_hidden];
		}
		for (int i = 0; i < n_input; i++) {
			for (int k = 0; k < n_hidden; k++) {
				ih_weight[i][k] = (rand() / (float)RAND_MAX) - 0.5;
			}
		}

		hh_weight = new float** [n_layer - 1];
		for (int i = 0; i < (n_layer - 1); i++) {
			hh_weight[i] = new float* [n_hidden];
			for (int k = 0; k < n_hidden; k++) {
				hh_weight[i][k] = new float[n_hidden];
			}
		}
		for (int i = 0; i < (n_layer - 1); i++) {
			for (int k = 0; k < n_hidden; k++) {
				for (int l = 0; l < n_hidden; l++) {
					hh_weight[i][k][l] = (rand() / (float)RAND_MAX) - 0.5;
				}
			}
		}

		ho_weight = new float* [n_hidden];
		for (int i = 0; i < n_hidden; i++) {
			ho_weight[i] = new float[n_output];
		}
		for (int i = 0; i < n_hidden; i++) {
			for (int k = 0; k < n_output; k++) {
				ho_weight[i][k] = (rand() / (float)RAND_MAX) - 0.5;
			}
		}
	}
	float* Forward(float* inpt, float biasrate) {
		for (int i = 0; i < n_input; i++) {
			i_neuron[i] = inpt[i];
		}

		for (int i = 0; i < n_input; i++) {
			i_neuron[i] = 1 / (1 + pow(euler, -1 * i_neuron[i])); //i_sigmoid[i] = 1 / (1 + pow(euler, -1 * i_neuron[i]))
		}

		for (int i = 0; i < n_hidden; i++) {
			h_neuron[0][i] = ((((rand() / (float)RAND_MAX) * 2) - 1) * biasrate);
			for (int k = 0; k < n_input; k++) {
				h_neuron[0][i] += i_neuron[k] * ih_weight[k][i];
			}
		}

		for (int i = 0; i < n_hidden; i++) {
			h_neuron[0][i] = 1 / (1 + pow(euler, -1 * h_neuron[0][i]));
		}

		for (int l = 1; l < n_layer; l++) {
			for (int i = 0; i < n_hidden; i++) {
				h_neuron[l][i] = ((((rand() / (float)RAND_MAX) * 2) - 1) * biasrate);
				for (int k = 0; k < n_hidden; k++) {
					h_neuron[l][i] += h_neuron[l - 1][k] * hh_weight[l - 1][k][i];
				}
			}

			for (int i = 0; i < n_hidden; i++) {
				h_neuron[l][i] = 1 / (1 + pow(euler, -1 * h_neuron[l][i]));
			}
		}

		for (int i = 0; i < n_output; i++) {
			o_neuron[i] = ((((rand() / (float)RAND_MAX) * 2) - 1) * biasrate);
			for (int k = 0; k < n_hidden; k++) {
				o_neuron[i] += h_neuron[n_layer - 1][k] * ho_weight[k][i];
			}
		}

		return o_neuron;
	}
	float Update(float lrate, float* d_output) {
		cout << sizeof(d_output) / sizeof(d_output[0]) << endl;
		if ((sizeof(d_output) / sizeof(d_output[0])) != n_output) {
			cout << "parameter size does not match" << endl;
			exit(0);
		} 

		float* o_error; 
		float** h_error;
		int ttlerror, rtnerror;

		o_error = new float[n_output];
		for (int i = 0; i < n_output; i++) {
			o_error[i] = d_output[i] - o_neuron[i];
		}

		h_error = new float* [n_layer];
		for (int i = 0; i < n_layer; i++) {
			h_error[i] = new float[n_hidden];
		}
		for (int i = n_layer - 1; i != 0; i--) {
			for (int k = 0; k < n_hidden; k++) {
				ttlerror = 0;
				if (i == n_layer - 1) {
					for (int o = 0; o < n_output; o++) {
						ttlerror += ho_weight[k][o] * o_error[o]
					}
				}
				else {
					for (int o = 0; o < n_hidden; o++) {
						ttlerror += hh_weight[i][k][o] * h_error[i+1][o];
					}
				}
				h_error[i][k] = h_neuron[i][k] * (1 - h_neuron[i][k]) * ttlerror;
			}
		}


		for (int i = 0; i < n_hidden; i++) {
			for (int k = 0; k < n_output; k++) {
				ho_weight[i][k] += (lrate * o_error[k] * h_neuron[n_layer - 1][i]);
			}
		}

		for (int l = 1; l < n_layer; l++) {
			for (int i = 0; i < n_hidden; i++) {
				for (int k = 0; k < n_hidden; k++) {
					hh_weight[l - 1][i][k] += (lrate * h_error[l][k] * h_neuron[][i]);
				}
			}
		}

		for (int i = 0; i < n_input; i++) {
			for (int k = 0; k < n_hidden; k++) {
				ih_weight[i][k] += (lrate * h_error[0][k] * i_neuron[i]);
			}
		}


		rtnerror = 0;
		for (int i = 0; i < n_output; i++) {
			rtnerror += o_error[i] * o_error[i];
		}
		rtnerror /= 2 * n_output;

		delete[] o_error;
		for (int i = 0; i < n_layer; i++) {
			delete[] h_error[i]; 
		}
		delete[] h_error; 

		return rtnerror;
	}
	void Save(string filename) {
		ofstream MyFile(filename);
		MyFile << n_input << "," << n_hidden << "," << n_layer << "," << n_output << "\n";

		for (int i = 0; i < n_input; i++) {
			for (int k = 0; k < (n_hidden - 1); k++) {
				MyFile << ih_weight[i][k] << ",";
			}
			MyFile << ih_weight[i][n_hidden - 1] << "\n";
		}
		for (int l = 0; l < (n_layer - 1); l++) {
			for (int i = 0; i < n_hidden; i++) {
				for (int k = 0; k < (n_hidden - 1); k++) {
					MyFile << hh_weight[l][i][k] << ",";
				}
				MyFile << hh_weight[l][i][n_hidden - 1] << "\n";
			}
		}
		for (int i = 0; i < (n_hidden - 1); i++) {
			for (int k = 0; k < (n_output - 1); k++) {
				MyFile << ho_weight[i][k] << ",";
			}
			MyFile << ho_weight[i][n_output - 1] << "\n";
		}
		for (int k = 0; k < (n_output - 1); k++) {
			MyFile << ho_weight[n_hidden - 1][k] << ",";
		}
		MyFile << ho_weight[n_hidden - 1][n_output - 1];

		MyFile.close();
	}
	void SaveNeuron(string filename) {
		ofstream MyFile(filename);
		MyFile << n_input << "," << n_hidden << "," << n_layer << "," << n_output << "\n";

		for (int i = 0; i < n_input; i++) {
			MyFile << i_neuron[i] << ",";
		}
		MyFile << i_neuron[n_input - 1] << "\n";
		for (int i = 0; i < n_layer; i++) {
			for (int k = 0; k < (n_hidden - 1); k++) {
				MyFile << h_neuron[i][k] << ",";
			}
			MyFile << h_neuron[i][n_hidden - 1] << "\n";
		}
		for (int i = 0; i < n_output; i++) {
			MyFile << o_neuron[i] << ",";
		}
		MyFile << o_neuron[n_output - 1];

		MyFile.close();
	}
	void Load(string filename) {
		ifstream MyFile(filename);
		string lines;
		float sizecheck[4] = { n_input,n_hidden,n_layer,n_output };

		for (int i = 0; i < 1 && getline(MyFile, lines); i++) {
			stringstream ss(lines);
			string num;
			for (int k = 0; k < 4 && getline(ss, num, ','); k++) {
				if (stoi(num) != sizecheck[k]) {
					cout << "Error loading file: Size not match\n";
					exit(0);
				}
			}
		}
		for (int i = 0; i < n_input && getline(MyFile, lines); i++) {
			stringstream ss(lines);
			string weight;
			for (int k = 0; k < n_hidden && getline(ss, weight, ','); k++) {
				ih_weight[i][k] = stof(weight);
			}
		}
		for (int l = 0; l < (n_layer - 1); l++) {
			for (int i = 0; i < n_hidden && getline(MyFile, lines); i++) {
				stringstream ss(lines);
				string weight;
				for (int k = 0; k < n_hidden && getline(ss, weight, ','); k++) {
					hh_weight[l][i][k] = stof(weight);
				}
			}
		}
		for (int i = 0; i < n_hidden && getline(MyFile, lines); i++) {
			stringstream ss(lines);
			string weight;
			for (int k = 0; k < n_output && getline(ss, weight, ','); k++) {
				ho_weight[i][k] = stof(weight);
			}
		}

		MyFile.close();
	}

	//private:


};

