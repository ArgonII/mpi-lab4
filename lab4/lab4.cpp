#include <iostream>
#include <vector>
#include <iomanip>
#include <mpi.h>

using namespace std;

int main(int argc, char* argv[])
{
	MPI_Init(&argc, &argv);

	int procNum;
	int procRank;

	MPI_Comm_size(MPI_COMM_WORLD, &procNum);
	MPI_Comm_rank(MPI_COMM_WORLD, &procRank);
	int n = 8;
	int m = 8;

	if (n % procNum != 0) {
		{
			if (procRank == 0) {
				std::cout << "Error. Number of rows must be divisible by number of processes." << endl;
			}
			MPI_Finalize();
			return 0;
		}
	}

	int rowsPerProcess = n / procNum;
	int elementsPerProcess = rowsPerProcess * m;

	vector<int> matrix;

	if (procRank == 0) {
		for (int i = 0; i < 35; i++) { cout << "="; }
		std::cout << endl;
		std::cout << endl;
		std::cout << " Lab. work #4.\n Foundaitions of MPI.\n Vusatyi Denys. V4.\n";
		std::cout << endl;
		for (int i = 0; i < 35; i++) { cout << "="; }
		std::cout << endl;

		cout << "n = " << n << endl;
		cout << "procNum = " << procNum << endl;
		cout << "n % procNum = " << n % procNum << endl;

		matrix.resize(n * m);
		srand(time(0));
		cout << endl;

		for (int i = 0; i < n; i++) {
			for (int j = 0; j < m; j++) {
				matrix[i * m + j] = rand() % 21 - 10;
			}
		}
		for (int i = 0; i < n; i++) {
			for (int j = 0; j < m; j++) {
				std::cout << std::setw(4) << matrix[i * m + j] << "\t ";
			}
			cout << endl;
		}
		cout << endl;
		cout << endl;

	}
	

	vector <int> localMatrix(elementsPerProcess);
	
	MPI_Scatter(
		matrix.data(),
		elementsPerProcess,
		MPI_INT,
		localMatrix.data(),
		elementsPerProcess,
		MPI_INT,
		0,
		MPI_COMM_WORLD
	);
	int localNegativeCount = 0;

	MPI_Barrier(MPI_COMM_WORLD);
	for (int rank = 0; rank < procNum; rank++) {
		if (procRank == rank) {
			cout << "RANK: " << procRank << ". Received elements:\n";
			for (int i = 0; i < rowsPerProcess; i++) {
				int localLocalNegativeCount = 0;
				for (int j = 0; j < m; j++) {
					if (localMatrix[i * m + j] < 0) {
						localLocalNegativeCount++;
					}
					std::cout << std::setw(4) << localMatrix[i * m + j] << "\t";
				}
				cout << "Negative count of row (" << procRank * rowsPerProcess + i << "):" << localLocalNegativeCount;
				localNegativeCount=+ localLocalNegativeCount;
				std::cout << endl;
			}
		}
		MPI_Barrier(MPI_COMM_WORLD);
	}

	int totalNegativeCount;
	MPI_Reduce(
		&localNegativeCount,
		&totalNegativeCount,
		1,
		MPI_INT,
		MPI_SUM,
		0,
		MPI_COMM_WORLD
	);

	std::cout << endl;
	if (procRank == 0) {
		for (int i = 0; i < 25; i++) { cout << "="; }
		std::cout << endl;
		cout << "TOTAL NEGATIVE COUNT: " << totalNegativeCount << endl;
		for (int i = 0; i < 25; i++) { cout << "="; }
	}

	MPI_Finalize();

	return 0;
}

