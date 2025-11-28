//_______________________________________________________________
// 	    Project: Self-Organized Criticality 
// 	    Example: Forest Fires
//________________________________________________________________

#include <cstdlib>
#include <ctime>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cmath> 
#include <stack>
#include <sys/stat.h> 
#include <sys/types.h>
#include <unistd.h>

//////////////////////////////////////////////////////////////////////////////////////
//                               Adjustable Parameters                            
//////////////////////////////////////////////////////////////////////////////////////

int L=200;
int N=L*L+1;
int steps=200000;
int equilibriumsteps=100000;
double theta=500; //=p/f
int L_max_sparkflight=500; //maximum spark flight distance
int scale=4;//how many fields are 20ha

//////////////////////////////////////////////////////////////////////////////////////
//                               Symbolic Constants                             
//////////////////////////////////////////////////////////////////////////////////////

int perimeter=-N;//perimeter site
int outerperimeter=(-N-1);//outer perimeter site
int temp=-2*N-1;//temp value for int countarea(int);

//////////////////////////////////////////////////////////////////////////////////////
//                        Required Variables / Measurements                          
//////////////////////////////////////////////////////////////////////////////////////

const double PI=3.1415926535898;
std::stack<int> perimeterdistribution;//stack with perimeter sizes
int *parent;
int *cluster;
int treecount=0;
double treedensity=0;
double totaldensity=0;
double sparkflightcount=0;
int firegenerations=0;
int firecount=0;

void initialise(std::ostream &fireshape);
std::string create_dir();
std::string create_dir_sub(std::string name);
std::string create_file(std::string name);
void create_gnuscript(std::ostream &gnuscript);
std::string foldername;
inline int randomspot()
{return (1+(N-1)*(double)rand()/(RAND_MAX+1.0));}


//////////////////////////////////////////////////////////////////////////////////////
//                             Simulation Methods                              
//////////////////////////////////////////////////////////////////////////////////////

int find(int index);//finds root of index
int merge(int x,int y);//merges cluster at x,y and returns root index
void grow(int x);//grows tree at x, if x empty
void fire(int x,std::ostream &fireshape,bool statistics);//burns cluster of tree x
void sparkflight(int x,std::ostream &fireshape,bool statistics);//calculates flight path of a spark and calls fire again

//////////////////////////////////////////////////////////////////////////////////////
//                            Geometric Cluster Statistics                       
// Only findperimeter is called directly and calls the other methods itself
//////////////////////////////////////////////////////////////////////////////////////

void findperimeter(int x,std::ostream &fireshape);//searches and marks perimeter fields for other methods
void identify_outerperimeter();//searches and marks the outer perimeter after calling findperimeter
int countarea(int root);//returns area of a cluster
int sumofneighbors(int x,int root);//calculates number of neighbors of x with root
void countperimeter(int x,int root);//counts length of perimeter that x belongs to

//////////////////////////////////////////////////////////////////////////////////////
//                                 Output Methods                                  
//////////////////////////////////////////////////////////////////////////////////////

void print_snapshot(int t);//outputs part of the field
void print_clusterstat(int t);//creates cluster statistics


int main(int argc, char* argv[])
{
    switch(argc){
    default: 
	parent = new int[N];
	cluster = new int[N];
	break;
    case 2: theta=atoi(argv[1]);
	parent = new int[N];
	cluster = new int[N];
	perimeter=-N;
	outerperimeter=(-N-1);
	temp=-2*N-1;
	std::cout<<"Theta = "<<theta<<std::endl;break;
    case 3: theta=atoi(argv[1]);
	equilibriumsteps=atoi(argv[2]);
	perimeter=-N;
	outerperimeter=(-N-1);
	temp=-2*N-1;
	parent = new int[N];
	cluster = new int[N];
	std::cout<<"Theta = "<<theta<<"\t"<<"equilibriumsteps = "<<equilibriumsteps<<std::endl;break;
    case 7: theta=atoi(argv[1]);
	L=atoi(argv[2]);
	L_max_sparkflight=atoi(argv[3]);
	equilibriumsteps=atoi(argv[4]);
	steps=atoi(argv[5]);
	scale=atoi(argv[6]);
	N=L*L+1;
	perimeter=-N;
	outerperimeter=(-N-1);
	temp=-2*N-1;
	parent = new int[N];
	cluster = new int[N];
	std::cout<<"Theta = "<<theta<<"\t"<<"L = "<<L<<"\t";
	std::cout<<"FFLength = "<<L_max_sparkflight<<std::endl;
	std::cout<<"Equisteps = "<<equilibriumsteps<<"\t"<<"Steps = "<<steps<<"\t";
	std::cout<<"Scale = "<<scale<<std::endl;break;
    }
    

    foldername=create_dir();
    int random;
    std::ofstream density((create_file("density.dat")).c_str());
    std::ofstream fireshape((create_file("shape.dat")).c_str());
    std::ofstream stuff((create_file("stuff.dat")).c_str());
    std::ofstream gnuscript((create_file("anim-density.gp")).c_str());
    initialise(fireshape);
    
    clock_t start, end, intermediatetime; 
    start=clock(); 
    for(int t=0;t<equilibriumsteps;t++)
	{
	    for(int i=0;i<theta;i++)
		{
		    random=randomspot();
		    grow(random);
		}
	    random=randomspot();
	    fire(random,fireshape,false);
	    density<<t<<"\t"<<(double) treecount/(N-1)<<std::endl;
	    if(t%10000==0)
		{
		    std::cout<<t<<" equilibriumsteps done"<<std::endl;
		}
	}
    intermediatetime=clock();
    std::cout<<"Intermediate time after equilibration "<<((double)intermediatetime-start)/CLOCKS_PER_SEC<<" s"<<std::endl;
    for(int t=0;t<steps;t++)
	{
	    for(int i=0;i<theta;i++)
		{
		    random=randomspot();
		    grow(random);
		}
	    random=randomspot();
	    if(parent[random]!=0)
		{
		    fire(random,fireshape,true);  
		}
	    
	    //print_snapshot(t);
	    if(t%400==0){
		print_clusterstat(t);
	    }
	    totaldensity+=(double) treecount/(N-1);
	    density<<t+equilibriumsteps<<"\t"<<(double) treecount/(N-1)<<std::endl;
	    if(t%10000==0){
		std::cout<<"Step "<<t<<" "<<"successful !"<<"\t";
		std::cout<<"Spark flight count "<<sparkflightcount<<std::endl;
		sparkflightcount=0;
	    }
	}
    stuff<<(double)firegenerations/firecount<<"\t"<<totaldensity/steps<<std::endl;
    std::cout<<(double)firegenerations/firecount<<"\t"<<totaldensity/steps<<std::endl;
    create_gnuscript(gnuscript);
    end=clock();
    std::cout<<"Simulation successfully completed. Runtime: "<<((double)(end-start))/CLOCKS_PER_SEC<<" s"<<std::endl;
    std::cout<<std::endl;
    std::cout<<"Runtime for equilibrium: "<<((double)intermediatetime-start)/CLOCKS_PER_SEC<<" s"<<std::endl;
    std::cout<<"Runtime for steps: "<<((double)end-intermediatetime)/CLOCKS_PER_SEC<<" s"<<std::endl;
    return 0;
}	

std::string create_dir() 
{ 
    std::stringstream ss;
    ss<<"t"<<theta<<"_L"<<L<<"_FF"<<L_max_sparkflight<<"_M"<<scale; 
    
    if((mkdir(ss.str().c_str(),0755))){
	std::string name=ss.str();
	ss.str(create_dir_sub(name));
    }
    return ss.str();
}

std::string create_dir_sub(std::string name) 
{ 
    std::stringstream ss;
    ss<<name<<".";
    if((mkdir(ss.str().c_str(),0755))){
	std::string name=ss.str();
	ss.str(create_dir_sub(name));
    }
    return ss.str();
}

std::string create_file(std::string name) 
{
    std::stringstream ss;
    ss<<foldername<<"/"<<name;
    return ss.str();
}

void create_gnuscript(std::ostream &gnuscript){
    gnuscript<<"reset"<<std::endl;
    gnuscript<<"set terminal postscript enhanced color solid"<<std::endl;
    gnuscript<<"set output \"density.eps\""<<std::endl;
    gnuscript<<"set title \"equi: "<<equilibriumsteps<<", steps: "<<steps<<"\""<<std::endl;
    gnuscript<<"set xlabel \"Step\""<<std::endl;
    gnuscript<<"set ylabel \"Tree Density\""<<std::endl;
    gnuscript<<"plot \"density.dat\" using 1:2 notitle"<<std::endl;

    chdir(foldername.c_str());
    system("echo \"load \'anim-density.gp\'\"|gnuplot");
    chdir("..");
    
}

void initialise(std::ostream &fireshape)
{
    srand(time(NULL));
    for(int i=0;i<N;i++)
	{
	    parent[i]=cluster[i]=0;
	}
    //fireshape<<"#Cluster category "<<"Total island area "<<"shape index ";
    //fireshape<<"edge index "<<"island size "<<"number of islands"<<std::endl;
}


//////////////////////////////////////////////////////////////////////////////////////
// Receives indices and recursively searches for the root index. In case 0,      
// simply returns 0.                                                         
//////////////////////////////////////////////////////////////////////////////////////

int find(int index)//receives index, searches root index
{
    if(parent[index]==0)
	{
	    return 0;
	}
    while(parent[index]>0)
	{
	    index=parent[index];
	}
    return index;
}


//////////////////////////////////////////////////////////////////////////////////////
// Receives root(!) index and connects the corresponding clusters. If one 
// of the two delivered values ==0, nothing is done. The return value is   
// always the root of the largest resulting cluster, or 0, if x==y==0.          
//////////////////////////////////////////////////////////////////////////////////////

int merge(int x,int y)
{
    if((x==0)&&(y==0))
	{
	    return 0;
	}
    if(x==0)
	{
	    return y;
	}
    if(y==0)
	{
	    return x;
	}
    if(x==y)
	{
	    return x; 
	}
    
    if(parent[x]<parent[y])
	{
	    cluster[-parent[y]]--; //Remove old cluster from statistics
	    cluster[-parent[x]]--;
	    parent[x]+=parent[y];
	    parent[y]=x;
	    cluster[-parent[x]]++; //New cluster is added
	    return x;
	    
	}else
	{
	    cluster[-parent[y]]--;
	    cluster[-parent[x]]--;
	    parent[y]+=parent[x];
	    parent[x]=y;
	    cluster[-parent[y]]++;
	    return y;
	}
}


//////////////////////////////////////////////////////////////////////////////////////
// Should plant a tree at x, if x empty. For this, the roots of all        
// neighbors must be searched. merge is called with the respective roots counter-        
// clockwise, as these clusters are connected by the new tree.
// At the same time, the cluster statistics (cluster[]) are updated. After   
// all neighbors are corrected, we "plant" the tree and must update        
// cluster[] again.                                                         
//////////////////////////////////////////////////////////////////////////////////////

void grow(int x)
{
    int neighbor1,neighbor2;
    if(parent[x]==0)
	{
	    treecount++;
	    if(x<=L)                           //top
		{
		    neighbor1=0;
		}else
		{
		    neighbor1=find(x-L);
		}
	    if((x%L==1)||(x<=L))               //top left
		{
		    neighbor2=0;
		}else
		{
		    neighbor2=find(x-1-L);
		}
	    neighbor1=merge(neighbor1,neighbor2); //store the larger root

	    if(x%L==1)                         //...
		{
		    neighbor2=0;
		}else
		{
		    neighbor2=find(x-1);
		}
	    neighbor1=merge(neighbor1,neighbor2);

	    if((x>(N-L-1))||(x%L==1))
		{
		    neighbor2=0;
		}else
		{
		    neighbor2=find(x+L-1);
		}
	    neighbor1=merge(neighbor1,neighbor2);

	    if(x>(N-L-1))
		{
		    neighbor2=0;
		}else
		{
		    neighbor2=find(x+L);
		}
	    neighbor1=merge(neighbor1,neighbor2);
	    
	    if((x%L==0)||(x>(N-L-1)))
		{
		    neighbor2=0;
		}else
		{
		    neighbor2=find(x+1+L);
		}
	    neighbor1=merge(neighbor1,neighbor2);
	    
	    if(x%L==0)
		{
		    neighbor2=0;
		}else
		{
		    neighbor2=find(x+1);
		}
	    neighbor1=merge(neighbor1,neighbor2);
	    
	    if((x%L==0)||(x<=L))                  //top right   
		{
		    neighbor2=0;
		}else
		{
		    neighbor2=find(x+1-L);
		}
	    parent[x]=merge(neighbor1,neighbor2);
	    	    
	    if(parent[x]>0)
		{
		    cluster[-parent[parent[x]]]--;//Enter new cluster in statistics
		    parent[parent[x]]--;          //and increase its mass (negative)
		    cluster[-parent[parent[x]]]++;
		}else
		{
		    parent[x]--;                  //x is new cluster!
		    cluster[1]++;
		}	    
	    
	}
}


//////////////////////////////////////////////////////////////////////////////////////
// Should burn entire cluster at x, if x not empty. Two stacks are used for this.
// Tree x is placed on the current stack and set to 0          
// (burned). In each step, one of the stacks is now processed. The     
// top entry is removed, its neighbors are placed on the next stack 
// and set to 0. In the second while loop, the now    
// filled next stack is processed according to the same principle (copying stacks with
// current=next; would cost more runtime). If after such an iteration the 
// current stack is empty, we are done. Spark flight can optionally be        
// called at the end.                                                                
//////////////////////////////////////////////////////////////////////////////////////

void fire(int x,std::ostream &fireshape,bool statistics)
{
    int y;
    int generation=0;
    if(parent[x]==0){
	return;
    }
    //if(statistics){
	//findperimeter(x,fireshape);
    //}
    treecount+=parent[find(x)];//Keep statistics
    cluster[-parent[find(x)]]--;//remove cluster from statistics
    std::stack<int> current;
    std::stack<int> next;
    current.push(x);
    parent[x]=0;
    do{
	while(!current.empty())
	    {
		y=current.top();
		current.pop();
		if((y>L)&&(parent[y-L]!=0))
		    {
			next.push(y-L);
			parent[y-L]=0;
		    }
		if((y>L)&&(y%L!=1)&&(parent[y-L-1]!=0))
		    {
			next.push(y-L-1);
			parent[y-L-1]=0;
		    }
		if((y%L!=1)&&(parent[y-1]!=0))
		    {
			next.push(y-1);
			parent[y-1]=0;
		    }	
		if((y%L!=1)&&(y<(N-L))&&(parent[y-1+L]!=0))
		    {
			next.push(y-1+L);
			parent[y-1+L]=0;
		    }	
		if((y<(N-L))&&(parent[y+L]!=0))
		    {
			next.push(y+L);
			parent[y+L]=0;
		    }
		if((y<(N-L))&&(y%L!=0)&&(parent[y+L+1]!=0))
		    {
			next.push(y+L+1);
			parent[y+L+1]=0;
		    }
		if((y%L!=0)&&(parent[y+1]!=0))
		    {	
			next.push(y+1);
			parent[y+1]=0;
		    }
		if((y%L!=0)&&(y>L)&&(parent[y+1-L]!=0))
		    {	
			next.push(y+1-L);
			parent[y+1-L]=0;
		    }
	    }
	if(statistics){
	    generation++;
	    if(!next.empty()){
	    	generation++;
	    }
	}
	while(!next.empty())
	    {
		y=next.top();
		next.pop();
		if((y>L)&&(parent[y-L]!=0))
		    {
			current.push(y-L);
			parent[y-L]=0;
		    }
		if((y>L)&&(y%L!=1)&&(parent[y-L-1]!=0))
		    {
			current.push(y-L-1);
			parent[y-L-1]=0;
		    }
		if((y%L!=1)&&(parent[y-1]!=0))
		    {
			current.push(y-1);
			parent[y-1]=0;
		    }	
		if((y%L!=1)&&(y<(N-L))&&(parent[y-1+L]!=0))
		    {
			current.push(y-1+L);
			parent[y-1+L]=0;
		    }	
		if((y<(N-L))&&(parent[y+L]!=0))
		    {
			current.push(y+L);
			parent[y+L]=0;
		    }
		if((y<(N-L))&&(y%L!=0)&&(parent[y+L+1]!=0))
		    {
			current.push(y+L+1);
			parent[y+L+1]=0;
		    }
		if((y%L!=0)&&(parent[y+1]!=0))
		    {	
			current.push(y+1);
			parent[y+1]=0;
		    }
		if((y%L!=0)&&(y>L)&&(parent[y+1-L]!=0))
		    {	
			current.push(y+1-L);
			parent[y+1-L]=0;
		    }
	    }
    }while(!current.empty());
    if(statistics){
	firecount++;
	firegenerations+=generation;}
    sparkflight(x,fireshape,statistics);//spark flight :)
}


//////////////////////////////////////////////////////////////////////////////////////
// Snapshot from system center is written to 'config'+t'.dat'                    
//////////////////////////////////////////////////////////////////////////////////////

void print_snapshot(int t)
{
    std::ostringstream filename; 	
    std::string name;                   
    filename.str("");                  
    filename<<"conf"<<t<<".dat";			
    std::ofstream config(create_file(filename.str().c_str()).c_str(),std::ios::out); 
    if(L<1500)
	{
	    for(int i=1;i<N;i++)
		{
		    if(parent[i]!=0)
			{
			    config<<(i-1)%L+1<<"\t"<<(i-1)/L+1<<"\t"<<1<<std::endl;
			}else{
			config<<(i-1)%L+1<<"\t"<<(i-1)/L+1<<"\t"<<0<<std::endl;
		    }
		}
	    config.close();
	    return;
	}
    
    for(int j=(L-1000)/2;j<=(L+1000)/2;j++)
	{
	    for(int i=(L-1000)/2+L*j;i<=(L+1000)/2+L*j;i++)
		{
		    if(parent[i+1]!=0)
			{
			    config<<(i-1)%L+1<<"\t"<<(i-1)/L+1<<"\t"<<1<<std::endl;
			}else{
			config<<(i-1)%L+1<<"\t"<<(i-1)/L+1<<"\t"<<0<<std::endl;
		    }
		}
	    config.close();
	    
	}
}


//////////////////////////////////////////////////////////////////////////////////////
// Output of cluster statistics to 'clusterstat' +t '.dat'                         
//////////////////////////////////////////////////////////////////////////////////////

void print_clusterstat(int t)
{
    std::ostringstream filename;
    filename.str("");                         
    filename<<"clusterstat"<<t<<".dat";       
    std::ofstream clusterstat((create_file(filename.str().c_str())).c_str()); 
    for(int i=1;i<N;i++)
	{
	    if(cluster[i]!=0)
		{
		    clusterstat<<i<<"\t"<<cluster[i]<<std::endl;
		}
	}
    clusterstat.close();
}



//////////////////////////////////////////////////////////////////////////////////////
// Creates geometric cluster statistics with the help of other cluster stat methods.                
// If the cluster containing x touches the edge, we don't consider it.
// If it does, all edge fields are searched, i.e. empty fields where     
// at least one neighbor points to root(x). These are marked (=perimeter).   
// Then identify_outerperimeter() is called to mark the outer edge with          
// outer_perimeter, so that countarea(x) can count the area.
// The values are then output.                                              
//////////////////////////////////////////////////////////////////////////////////////


void findperimeter(int x,std::ostream &fireshape)
{
    int root=find(x);
    int size=-parent[root];
    if(size<scale){ //too small for our statistics
	return;}
    if(size>scale*1000){ //too large
	return;}
    
    for(int i=1;i<=L;i++)//We don't consider edge clusters - only burn these !!
	{
	    if(find(i)==root){
		return;}
	}
    for(int i=L+1;i<=(N-L);i=i+L)
	{
	    if(find(i)==root){
		return;}
	}
    for(int i=L;i<N;i=i+L)
	{
	    if(find(i)==root){
		return;}
	}
    for(int i=(N-L);i<N;i++)
	{
	    if(find(i)==root){
		return;}
	}

    for(int i=1;i<N;i++)//Search edge fields and set to perimeter
	{
	    if(parent[i]==0)
		{
		    if(i>L)
			{
			    if((find(i-L)==root))
				{
				    parent[i]=perimeter;
				    continue;
				}
			    if((i%L!=1)&&(find(i-1-L)==root))
				{
				    parent[i]=perimeter;
				    continue;
				}
			    if((i%L!=0)&&(find(i+1-L)==root))
				{
				    parent[i]=perimeter;
				    continue;
				}
			}
		    if((i%L!=1)&&(find(i-1)==root))
			{
			    parent[i]=perimeter;
			    continue;
			}
		    if((i%L!=0)&&(find(i+1)==root))
			{
			    parent[i]=perimeter;
			    continue;
			}
		    if(i<(N-L))
			{
			    if(find(i+L)==root)
				{
				    parent[i]=perimeter;
				    continue;
				}
			    if((i%L!=1)&&(find(i-1+L)==root))
				{
				    parent[i]=perimeter;
				    continue;
				}
			    if((i%L!=0)&&(find(i+1+L)==root))
				{
				    parent[i]=perimeter;
				    continue;
				}
			}
		}
	}
    
    identify_outerperimeter();//after these two steps, only the
    int area=countarea(root); //perimeter sites are marked in the field

    for(int i=1;i<N;i++)
	{	    
	    if(parent[i]==perimeter)//if edge field, count length!
		{
		    countperimeter(i,root);
		}
	} //after this loop the field is "normal" again


    int size_islands=(int) perimeterdistribution.size();//Number of islands (+1 because of outer perimeter)
    int inner_perimeter=0;
    //std::cout<<"The island count is "<<size_islands-1<<std::endl;
    
    //All but the last entry in the stack are inner perimeters
    //->Calculate sum of inner perimeter lengths.

    for(int i=0;i<size_islands-1;i++)
	{
	    inner_perimeter+=perimeterdistribution.top();
	    perimeterdistribution.pop();
	}
    
    
    if(size<2*scale)
	{
	    fireshape<<"1"<<"\t";
	}else{
	if(size<10*scale)
	    {
		fireshape<<"2"<<"\t";
	    }else{
	    if(size<20*scale)
		{
		    fireshape<<"3"<<"\t";
		}else{
		if(size<100*scale)
		    {
			fireshape<<"4"<<"\t";
		    }else{
		    fireshape<<"5"<<"\t";
		}
	    }
	}
    }
    //Cluster category << total island area << shape index << edge index
    //<<median island size<< number of islands
    
    fireshape<<1-(double)size/area<<"\t"<<perimeterdistribution.top()/(2*sqrt(PI*area))<<"\t";
    fireshape<<(perimeterdistribution.top()+inner_perimeter)/(2*sqrt(PI*size))<<"\t";
    if((size_islands-1)==0){
	 fireshape<<0<<"\t"<<0<<std::endl;
    }else{
	fireshape<<(double)((area-size)/(size_islands-1))*20.0/scale<<"\t";
	fireshape<<(double)(size_islands-1)/(-parent[root])*5.0*scale<<std::endl;
    }

    //Cluster size << outer perimeter << inner << number of islands << area
    //fireshape<<-parent[root]<<"\t"<<perimeterdistribution.top()<<"\t";
    //fireshape<<inner_perimeter<<"\t"<<size_islands-1<<"\t"<<area<<std::endl; //OLD OUTPUT
    perimeterdistribution.pop();
}


//////////////////////////////////////////////////////////////////////////////////////
// Helper method for findperimeter. Goes through the field starting from top left and   
// searches for perimeter fields (these have been marked beforehand). The first one 
// found definitely belongs to the outer perimeter. This should be marked. 
// Analogous to fire(int), stacks are created and the (uniquely marked) 
// perimeter is "burned", i.e. set to outerperimeter.                         
//////////////////////////////////////////////////////////////////////////////////////


void identify_outerperimeter()
{
    std::stack<int> current;
    std::stack<int> next;
    int i=1;
    while(parent[i]!=perimeter){
	i++;
    }
    current.push(i);
    parent[i]=outerperimeter;
    do{
	while(!current.empty())
	    {
		i=current.top();
		current.pop();
		if((i>L)&&(parent[i-L]==perimeter))
		    {
			next.push(i-L);
			parent[i-L]=outerperimeter;
		    }
		if((i>L)&&(i%L!=1)&&(parent[i-L-1]==perimeter))
		    {
			next.push(i-L-1);
			parent[i-L-1]=outerperimeter;
		    }
		if((i%L!=1)&&(parent[i-1]==perimeter))
		    {
			next.push(i-1);
			parent[i-1]=outerperimeter;
		    }	
		if((i%L!=1)&&(i<(N-L))&&(parent[i-1+L]==perimeter))
		    {
			next.push(i-1+L);
			parent[i-1+L]=outerperimeter;
		    }	
		if((i<(N-L))&&(parent[i+L]==perimeter))
		    {
			next.push(i+L);
			parent[i+L]=outerperimeter;
		    }
		if((i<(N-L))&&(i%L!=0)&&(parent[i+L+1]==perimeter))
		    {
			next.push(i+L+1);
			parent[i+L+1]=outerperimeter;
		    }
		if((i%L!=0)&&(parent[i+1]==perimeter))
		    {	
			next.push(i+1);
			parent[i+1]=outerperimeter;
		    }
		if((i%L!=0)&&(i>L)&&(parent[i+1-L]==perimeter))
		    {	
			next.push(i+1-L);
			parent[i+1-L]=outerperimeter;
		    }
	    }
	
	while(!next.empty())
	    {
		i=next.top();
		next.pop();
		if((i>L)&&(parent[i-L]==perimeter))
		    {
			current.push(i-L);
			parent[i-L]=outerperimeter;
		    }
		if((i>L)&&(i%L!=1)&&(parent[i-L-1]==perimeter))
		    {
			current.push(i-L-1);
			parent[i-L-1]=outerperimeter;
		    }
		if((i%L!=1)&&(parent[i-1]==perimeter))
		    {
			current.push(i-1);
			parent[i-1]=outerperimeter;
		    }	
		if((i%L!=1)&&(i<(N-L))&&(parent[i-1+L]==perimeter))
		    {
			current.push(i-1+L);
			parent[i-1+L]=outerperimeter;
		    }	
		if((i<(N-L))&&(parent[i+L]==perimeter))
		    {
			current.push(i+L);
			parent[i+L]=outerperimeter;
		    }
		if((i<(N-L))&&(i%L!=0)&&(parent[i+L+1]==perimeter))
		    {
			current.push(i+L+1);
			parent[i+L+1]=outerperimeter;
		    }
		if((i%L!=0)&&(parent[i+1]==perimeter))
		    {	
			current.push(i+1);
			parent[i+1]=outerperimeter;
		    }
		if((i%L!=0)&&(i>L)&&(parent[i+1-L]==perimeter))
		    {	
			current.push(i+1-L);
			parent[i+1-L]=outerperimeter;
		    }
	    }
    }while(!current.empty());
    //std::cout<<"Outer perimeter identified"<<std::endl;
}


////////////////////////////////////////////////////////////////////////////////////
// Counts the area of the cluster. The outer perimeter is already appropriately  
// marked by identify_outerperimeter(). countarea() searches for the given   
// root. If found, we are in the cluster. Now the system with the two stacks runs analogously to fire() and
// "burns" the cluster away. To avoid losing             
// information, we always add the constant value temp=-2*N-1.   
// Since outerperimeter encloses the cluster, we never get out of the cluster. 
// After counting, we restore the field to the state before calling       
// identify_outerperimeter(), i.e. the perimeters are indistinguishable again. 
////////////////////////////////////////////////////////////////////////////////////

int countarea(int root)
{
    int i=1;
    int area=1;

    //Go somewhere inside the cluster
    while(find(i)!=root){
	i++;
    }
    std::stack<int> current;
    std::stack<int> next;
    current.push(i);
    parent[i]+=temp;
    do{
	while(!current.empty())
	    {
		i=current.top();
		current.pop();
		if(parent[i-L]>outerperimeter)
		    {
			next.push(i-L);
			parent[i-L]+=temp;
			area++;
		    }
		if(parent[i-L-1]>outerperimeter)
		    {
			next.push(i-L-1);
			parent[i-L-1]+=temp;
			area++;
		    }
		if(parent[i-1]>outerperimeter)
		    {
			next.push(i-1);
			parent[i-1]+=temp;
			area++;
		    }	
		if(parent[i-1+L]>outerperimeter)
		    {
			next.push(i-1+L);
			parent[i-1+L]+=temp;
			area++;
		    }	
		if(parent[i+L]>outerperimeter)
		    {
			next.push(i+L);
			parent[i+L]+=temp;
			area++;
		    }
		if(parent[i+L+1]>outerperimeter)
		    {
			next.push(i+L+1);
			parent[i+L+1]+=temp;
			area++;
		    }
		if(parent[i+1]>outerperimeter)
		    {	
			next.push(i+1);
			parent[i+1]+=temp;
			area++;
		    }
		if(parent[i+1-L]>outerperimeter)
		    {	
			next.push(i+1-L);
			parent[i+1-L]+=temp;
			area++;
		    }
	    }
	
	while(!next.empty())
	    {
		i=next.top();
		next.pop();
		if(parent[i-L]>outerperimeter)
		    {
			current.push(i-L);
			parent[i-L]+=temp;
			area++;
		    }
		if(parent[i-L-1]>outerperimeter)
		    {
			current.push(i-L-1);
			parent[i-L-1]+=temp;
			area++;
		    }
		if(parent[i-1]>outerperimeter)
		    {
			current.push(i-1);
			parent[i-1]+=temp;
			area++;
		    }	
		if(parent[i-1+L]>outerperimeter)
		    {
			current.push(i-1+L);
			parent[i-1+L]+=temp;
			area++;
		    }	
		if(parent[i+L]>outerperimeter)
		    {
			current.push(i+L);
			parent[i+L]+=temp;
			area++;
		    }
		if(parent[i+L+1]>outerperimeter)
		    {
			current.push(i+L+1);
			parent[i+L+1]+=temp;
			area++;
		    }
		if(parent[i+1]>outerperimeter)
		    {	
			current.push(i+1);
			parent[i+1]+=temp;
			area++;
		    }
		if(parent[i+1-L]>outerperimeter)
		    {	
			current.push(i+1-L);
			parent[i+1-L]+=temp;
			area++;
		    }
	    }
    }while(!current.empty());

    for(int i=1;i<N;i++) //Repair field.
	{
	    if(parent[i]==outerperimeter)
		{
		    parent[i]=perimeter;
		}
	    if(parent[i]<(-N-1))
		{
		    parent[i]-=temp;
		}
	}
    return area;
}


//////////////////////////////////////////////////////////////////////////////////////
// Receives from findperimeter an index of a perimeter piece and the root of     
// the cluster to be examined. With the stack system, the entire       
// perimeter is "burned". But we must count the individual pieces differently     
// depending on how many "edges" they have with the cluster. The number of  
// edges is determined by the helper method sumofneighbors(position,root). The     
// resulting length is placed on the perimeterdistribution stack. It is  
// clear that the first perimeter is the outer one, since we always encounter it first.                                                                         
//////////////////////////////////////////////////////////////////////////////////////

void countperimeter(int x,int root)
{
    std::stack<int> current;
    std::stack<int> next;
    int perimeterlength=sumofneighbors(x,root);
    current.push(x);
    parent[x]=0;    
    do{
	while(!current.empty())
	    {
		x=current.top();
		current.pop();
		if((x>L)&&(parent[x-L]==perimeter))
		    {
			next.push(x-L);
			parent[x-L]=0;
			perimeterlength+=sumofneighbors(x-L,root);
		    }
		if((x>L)&&(x%L!=1)&&(parent[x-L-1]==perimeter))
		    {
			next.push(x-L-1);
			parent[x-L-1]=0;
			perimeterlength+=sumofneighbors(x-L-1,root);
		    }
		if((x%L!=1)&&(parent[x-1]==perimeter))
		    {
			next.push(x-1);
			parent[x-1]=0;
			perimeterlength+=sumofneighbors(x-1,root);
		    }	
		if((x%L!=1)&&(x<(N-L))&&(parent[x-1+L]==perimeter))
		    {
			next.push(x-1+L);
			parent[x-1+L]=0;
			perimeterlength+=sumofneighbors(x-1+L,root);
		    }	
		if((x<(N-L))&&(parent[x+L]==perimeter))
		    {
			next.push(x+L);
			parent[x+L]=0;
			perimeterlength+=sumofneighbors(x+L,root);
		    }
		if((x<(N-L))&&(x%L!=0)&&(parent[x+L+1]==perimeter))
		    {
			next.push(x+L+1);
			parent[x+L+1]=0;
			perimeterlength+=sumofneighbors(x+L+1,root);
		    }
		if((x%L!=0)&&(parent[x+1]==perimeter))
		    {	
			next.push(x+1);
			parent[x+1]=0;
			perimeterlength+=sumofneighbors(x+1,root);
		    }
		if((x%L!=0)&&(x>L)&&(parent[x+1-L]==perimeter))
		    {	
			next.push(x+1-L);
			parent[x+1-L]=0;
			perimeterlength+=sumofneighbors(x+1-L,root);
		    }
	    }
	
	while(!next.empty())
	    {
		x=next.top();
		next.pop();
		if((x>L)&&(parent[x-L]==perimeter))
		    {
			current.push(x-L);
			parent[x-L]=0;
			perimeterlength+=sumofneighbors(x-L,root);
		    }
		if((x>L)&&(x%L!=1)&&(parent[x-L-1]==perimeter))
		    {
			current.push(x-L-1);
			parent[x-L-1]=0;
			perimeterlength+=sumofneighbors(x-L-1,root);
		    }
		if((x%L!=1)&&(parent[x-1]==perimeter))
		    {
			current.push(x-1);
			parent[x-1]=0;
			perimeterlength+=sumofneighbors(x-1,root);
		    }	
		if((x%L!=1)&&(x<(N-L))&&(parent[x-1+L]==perimeter))
		    {
			current.push(x-1+L);
			parent[x-1+L]=0;
			perimeterlength+=sumofneighbors(x-1+L,root);
		    }	
		if((x<(N-L))&&(parent[x+L]==perimeter))
		    {
			current.push(x+L);
			parent[x+L]=0;
			perimeterlength+=sumofneighbors(x+L,root);
		    }
		if((x<(N-L))&&(x%L!=0)&&(parent[x+L+1]==perimeter))
		    {
			current.push(x+L+1);
			parent[x+L+1]=0;
			perimeterlength+=sumofneighbors(x+L+1,root);
		    }
		if((x%L!=0)&&(parent[x+1]==perimeter))
		    {	
			current.push(x+1);
			parent[x+1]=0;
			perimeterlength+=sumofneighbors(x+1,root);
		    }
		if((x%L!=0)&&(x>L)&&(parent[x+1-L]==perimeter))
		    {	
			current.push(x+1-L);
			parent[x+1-L]=0;
			perimeterlength+=sumofneighbors(x+1-L,root);
		    }
	    }
    }while(!current.empty());
    perimeterdistribution.push(perimeterlength);	    
}


//////////////////////////////////////////////////////////////////////////////////////
// Helper method for countperimeter(). Determines the number of edges that a       
// perimeter piece has with the cluster.                                              
//////////////////////////////////////////////////////////////////////////////////////

int sumofneighbors(int x,int root)
{
    int sum=0;
    if((x>L)&&(find(x-L)==root))
	{
	    sum++;
	}
    if((x<N-L)&&(find(x+L)==root))
	{
	    sum++;
	}
    if((x%L!=1)&&(find(x-1)==root))
	{
	    sum++;
	}
    if((x%L!=0)&&(find(x+1)==root))
	{
	    sum++;
	}
    return sum;
}


//////////////////////////////////////////////////////////////////////////////////////////
// First calculates the flight length of the spark (dependent on L_max_sparkflight), where the
// probability decreases linearly with length. Now a direction is 		
// rolled in which the spark flies. If the spot is calculated where the spark lands	
// fire is called again to burn the cluster.				
//////////////////////////////////////////////////////////////////////////////////////////

void sparkflight(int x,std::ostream &fireshape,bool statistics)
{
    int flightlength;
    int landingpoint;
    double a_1 =(double)rand()/(RAND_MAX+1.0);
    double a_2 =(double)rand()/(RAND_MAX+1.0);
    double direction=(double)rand()/(RAND_MAX+1.0);

                                //Calculate how far the spark flies (linear)
    if(a_1>=a_2){		//a_1 must be smaller than a_2 for a linear relationship to emerge, or vice versa
	flightlength=L_max_sparkflight*a_2; //Flight distance of the spark (between 1 and L_max)
    } 
    else{
	flightlength=L_max_sparkflight*a_1;
    }
    
    switch((int)(direction*4)){
    case 0: //right
	landingpoint=x+flightlength;
	if((landingpoint-1)/L==(x-1)/L){
	    if(parent[landingpoint]!=0){
		sparkflightcount++;
		fire(landingpoint,fireshape,statistics);
	    }
	    return;
	}
	sparkflight(x,fireshape,statistics);
	return;
	
    case 1: //left
	landingpoint=x-flightlength;
	if((landingpoint-1)<0){
	    sparkflight(x,fireshape,statistics);return;
	}
	if((landingpoint-1)/L==(x-1)/L){
	    if(parent[landingpoint]!=0){
		sparkflightcount++;
		fire(landingpoint,fireshape,statistics);
	    }
	    return;
	}
	sparkflight(x,fireshape,statistics);
	return;
	
    case 2: //up
	landingpoint=x-L*flightlength;
	if(((landingpoint)<N)&&((landingpoint)>0))
	    {
		if(parent[landingpoint]!=0)
		    {
			sparkflightcount++;
			fire(landingpoint,fireshape,statistics);
		    }
		return;
	    }
	sparkflight(x,fireshape,statistics);
	return;
    default: //down
	landingpoint=x+L*flightlength;
	if(((landingpoint)<N)&&((landingpoint)>0)){
	    if(parent[landingpoint]!=0){
		sparkflightcount++;
		fire(landingpoint,fireshape,statistics);
	    }
	    return;
	}
	sparkflight(x,fireshape,statistics);
    }
}
