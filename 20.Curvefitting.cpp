#include<bits/stdc++.h>
using namespace std;

int main(){
cout<<fixed<<setprecision(3);
int N,n,degree;
double x[100],y[100];

cout<<"Enter the number of data points:";
cin>>N;

cout<<"Enter the x values:"<<endl;
for(int i=0;i<N;i++)
    cin>>x[i];
cout<<endl;

cout<<"Enter the corresponding y values:"<<endl;
for(int i=0;i<N;i++)
    cin>>y[i];
cout<<endl;

cout<<"Enter the degree of the polynomial:";
cin>>degree;
cout<<endl;
n=degree+1;

double X[200]={0};
double a[100][101]={0};
double b[100]={0};

for(int i=0;i<2*degree+1;i++){
    for(int j=0;j<N;j++){
        X[i]+=pow(x[j],i);
    }
}

for(int i=0;i<n;i++){
    for(int j=0;j<N;j++){
        a[i][n]+=pow(x[j],i)*y[j];
    }
}

for(int i=0;i<n;i++){
    for(int j=0;j<n;j++){
        a[i][j]=X[i+j];
    }
}

for(int i=0;i<n;i++){
    for(int k=i+1;k<n;k++){
        if((fabs(a[i][i]))<fabs(a[k][i]))
        for(int j=0;j<=n;j++){
            swap(a[i][j],a[k][j]);
        }

    }
}

for(int i=0;i<n;i++){
    for(int j=i+1;j<n;j++){
        double factor=a[j][i]/a[i][i];
        for(int k=0;k<=n;k++){
            a[j][k]-=factor*a[i][k];
        }
    }
}


for(int i=n-1;i>=0;i--){
        b[i]=a[i][n];
    for(int j=i+1;j<n;j++){
        b[i]-=a[i][j]*b[j];
    }
    b[i]/=a[i][i];
}
cout<<"\nThe fitted curve is:\ny=";


for(int i=0;i<n;i++){

    if(i>0){
        if(b[i]>=0)
            cout<<" + ";
        else
            cout<<" - ";
    }

    cout<<fabs(b[i]);

    if(i>0)
        cout<<"x^"<<i;
}
cout<<endl;
cout<<endl;
return 0;
}
