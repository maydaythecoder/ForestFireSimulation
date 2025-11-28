#include <iostream>
#include <fstream>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <sstream>
#include <string>
#include <cmath> 
#include <stack>
#include <unistd.h>

using namespace std;
																																																																																						

int FF=0, theta, L=400,k;
double dump, edge, fsi,size;
std::string addpoint(std::string name);
double meanFsi1=0,meanFsi2=0,meanFsi3=0,meanFsi4=0,meanFsi5=0,amount1=0,amount2=0,amount3=0,amount4=0,amount5=0,sumFsiMean1=0,sumFsiMean2=0,sumFsiMean3=0,sumFsiMean4=0,sumFsiMean5=0,fsi1=0,fsi2=0,fsi3=0,fsi4=0,fsi5=0;
double meanEdge1=0,meanEdge2=0,meanEdge3=0,meanEdge4=0,meanEdge5=0,sumEdgeMean1=0,sumEdgeMean2=0,sumEdgeMean3=0,sumEdgeMean4=0,sumEdgeMean5=0;
int main(int argc, char* argv[])
{   ofstream averageList ("list.dat");
    stringstream folder;
    theta=1000;
    while (theta<=1075)
	{   for(k=2;k<=7;k++)
		{
	    	
	    	stringstream ss;
	    	ss<<"t"<<theta<<"_L"<<L<<"_0_M"<<k<<"/shape.dat";
	    	// size --- dump --- fsi --- edge -- dump --- dump
	    	ifstream inputFile(ss.str().c_str());
		inputFile>> size >>dump>> fsi >> edge >> dump >> dump;
		    while (inputFile.good())
			{
			 if (size ==1)
				{
				meanFsi1=fsi+meanFsi1;
				meanEdge1=edge+meanEdge1;
				amount1=amount1+1;
				}	
		 	 if (size ==2)
				{
				meanFsi2=fsi+meanFsi2;
				meanEdge2=meanEdge2+edge;
				amount2=amount2+1;
				}
			 if (size ==3)
				{
				meanFsi3=fsi+meanFsi3;
				meanEdge3=meanEdge3+edge;
				amount3=amount3+1;
				}
			 if (size ==4)
				{
				meanFsi4=fsi+meanFsi4;
				meanEdge4=meanEdge4+edge;				
				amount4=amount4+1;
				}
			 if (size ==5)
				{
				meanFsi5=fsi+meanFsi5;
				meanEdge5=meanEdge5+edge;				
				amount5=amount5+1;
				}
			inputFile>> size >>dump>> fsi >> edge >> dump >> dump;
			//std::cout<<fsi;
			}
		//string name=folder.str();
		//folder.str(addpoint(name));
		//std::cout<<k<<"-th iteration complete"<<std::endl;
    	sumFsiMean1=meanFsi1/amount1;
	sumFsiMean2=meanFsi2/amount2;
	sumFsiMean3=meanFsi3/amount3;
	sumFsiMean4=meanFsi4/amount4;
	sumFsiMean5=meanFsi5/amount5;
	sumEdgeMean1=meanEdge1/amount1;
	sumEdgeMean2=meanEdge2/amount2;
	sumEdgeMean3=meanEdge3/amount3;
	sumEdgeMean4=meanEdge4/amount4;
	sumEdgeMean5=meanEdge5/amount5;
	averageList<<theta<<"\t"<<k<<"\t"<<sumFsiMean1<<"\t"<<sumFsiMean2<<"\t"<<sumFsiMean3<<"\t"<<sumFsiMean4<<"\t"<<sumFsiMean5<<"\t"<<sumEdgeMean1<<"\t"<<sumEdgeMean2<<"\t"<<sumEdgeMean3<<"\t"<< sumEdgeMean4<<"\t"<<sumEdgeMean5<<std::endl;
	meanFsi1=0;
	meanFsi2=0;
	meanFsi3=0;
	meanFsi4=0;
	meanFsi5=0;
	meanEdge1=0;
	meanEdge2=0;
	meanEdge3=0;
	meanEdge4=0;
	meanEdge5=0;
 	FF=0;
	amount1=0;
	amount2=0;
	amount3=0;
	amount4=0;
	amount5=0;
    stringstream outputFileStream;
    outputFileStream<<"t"<<theta<<"_L"<<L<<"_0_M"<<k<<"/anim-cluster.gp";
    ofstream gnuplotScript(outputFileStream.str().c_str());
    gnuplotScript<<"reset"<<std::endl;
    gnuplotScript<<"set terminal postscript enhanced color solid"<<std::endl;
    gnuplotScript<<"set output \"density.eps\""<<std::endl;
    gnuplotScript<<"set xlabel \"Time\""<<std::endl;
    gnuplotScript<<"set ylabel \"Density\""<<std::endl;
    gnuplotScript<<"plot \"density.dat\" using 1:2 notitle"<<std::endl;
    stringstream gnuplotDirectory;
    gnuplotDirectory<<"t"<<theta<<"_L"<<L<<"_0_M"<<k;
    chdir(gnuplotDirectory.str().c_str());
    std::cout<<system("pwd");
    system("echo \"load \'anim-cluster.gp\'\"|gnuplot");
    chdir("..");	
} 
theta=theta+25;
 }     
   
    
    
}

std::string addpoint(std::string name){
    stringstream ss;
    ss<<name<<".";
    return ss.str();
}

