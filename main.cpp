#include<bits/stdc++.h>
#include <iostream>
#include <fstream>
#include <io.h>
#include <fcntl.h>
#include <windows.h>
#include <locale>
#include <string>
#include <chrono>
using namespace std;
typedef long long ll; 
typedef unsigned long long ull;
typedef double db;
const ull p=1313131;
map<ull,ll> mp;
map<ull,ll> vis;
vector<ll> a,b;
ll dp[2][500005];
ll sum1=0,sum2=0,cnt=0;
//hash对应表： 
//加密函数：hash=a*p*p+b*p+c 
/*
，: -17 -68 -116 
。: -29 -128 -126 
？: -17 -68 -97 
“ : -30 -128 -100 
” : -30 -128 -99 
：: -17 -68 -102 
- : -30 -128 -108 
、:  -29 -128 
*/ 
class PerformanceMonitor {
private:
    std::chrono::high_resolution_clock::time_point start_time;
public:
    void start() {
        start_time = std::chrono::high_resolution_clock::now();
        std::cout << "MonitorStart..." << std::endl;
    }

    void stop() {
        auto end_time = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(
            end_time - start_time);
        
        std::cout << "\n=== report ===" << std::endl;
        std::cout << "RunningTime: " << duration.count() << " ms" << std::endl;
        std::cout << "================\n" << std::endl;
    }
};
//为标点符号打上提前打好标记：
void initMap(){
    int a[8]={-17,-29,-17,-30,-30,-17,-30,-29};
    int b[8]={-68,-128,-68,-128,-128,-68,-128,-128};
    int c[8]={-116,-126,-97,-100,-99,-102,-108,-127};
    for(int i=0;i<=7;i++){
        ll x=a[i],y=b[i],z=c[i];
        vis[x*p*p+y*p+z]++;
    }
}
//利用DP：LCS求出二者的相似度：
ll check_similarity() {
    ll len1 = a.size(),len2=b.size();
    for(ll i = 1; i <= len1; i++) {
        for(ll j = 1; j <= len2; j++) {
        	ll v=(i%2);
            if(a[i-1] == b[j-1])
                dp[v][j] = max(dp[v][j], dp[v^1][j-1] + 1);
            else
                dp[v][j] = max(dp[v][j], max(dp[v^1][j], dp[v][j-1]));
        }
    }
    return dp[len1%2][len2];
}
//对读入的文件数据进行预处理：去除标点符号+空格，只保留汉字，利用Hash加密后：进行离散化处理； 
void preDealString(string x,ll op){
   for(int i=0;i<x.size();){
   		if((x[i]&0xF0) == 0xE0){
   			string v=x.substr(i,3);
            ull hash=v[0]*p*p+v[1]*p+v[2];
            if(vis[hash]){
                i+=3;
                continue;
            }
            if(!mp[hash]){
            	cnt++;
                mp[hash]=cnt;
            }
            if(op==1){
				sum1++;
                a.push_back(mp[hash]);
            }else{
            	sum2++;
                b.push_back(mp[hash]);
            }
   			i+=3;
		}else{
			i++;
		}
   }
}
//读入文件数据：
ll inPut(string s1,string s2){
    ifstream file1,file2;
    file1.open(s1);
    file2.open(s2);
    if(!file1.is_open()||!file2.is_open()) {
        cout << "Can not open the file!" << endl;
        return 1;
    }
    string line;
    while(getline(file1, line)){
    //	cout<<line<<'\n';
       preDealString(line,1);
    }
    while(getline(file2, line)){
    //	cout<<line<<'\n';
        preDealString(line,2);
    }
    file1.close();
    file2.close();
    return 0;
}
ll outPut(db ans,ll s1,ll s2,string s3){
	ofstream file3;
	file3.open(s3);
	if(!file3.is_open()) {
        cout << "Can not open the file!" << endl;
        return 1;
    }
	file3<<"原文总数："<<s1<<'\n';
	file3<<"疑似抄袭文章字数: "<<s2<<'\n';
	file3<<"相似度："<<fixed<<setprecision(2)<<ans<<'\n';
	file3.close();
	return 0;
}
//计算两篇论文相似度： 
db cal(ll s1,ll v1){
	db x1=s1,y1=v1; 
	if(x1==0)return 0;
	return y1/x1;
} 
/*
//主函数：  
原版路径：
F:\\project\\testData\\orig.txt
F:\\project\\testData\\orig2.txt 
F:\\project\\testData\\orig3.txt 
抄袭路径：
F:\\project\\testData\\test1.txt 
F:\\project\\testData\\test2.txt 
F:\\project\\testData\\test3.txt 
F:\\project\\testData\\test4.txt 
F:\\project\\testData\\test5.txt 
F:\\project\\testData\\test6.txt 
F:\\project\\testData\\test7.txt 
F:\\project\\testData\\test8.txt 
F:\\project\\testData\\test9.txt 
F:\\project\\testData\\test10.txt 
输出路径：
F:\\project\\outCome\\ans.txt
main.exe F:\\project\\testData\\orig.txt F:\\project\\testData\\test1.txt F:\\project\\outCome\\ans.txt
main.exe F:\\project\\testData\\orig.txt F:\\project\\testData\\test2.txt F:\\project\\outCome\\ans.txt
main.exe F:\\project\\testData\\orig.txt F:\\project\\testData\\test3.txt F:\\project\\outCome\\ans.txt
main.exe F:\\project\\testData\\orig.txt F:\\project\\testData\\test4.txt F:\\project\\outCome\\ans.txt
main.exe F:\\project\\testData\\orig.txt F:\\project\\testData\\test5.txt F:\\project\\outCome\\ans.txt

main.exe F:\\project\\testData\\orig2.txt F:\\project\\testData\\test6.txt F:\\project\\outCome\\ans.txt

main.exe F:\\project\\testData\\orig3.txt F:\\project\\testData\\test7.txt F:\\project\\outCome\\ans.txt
main.exe F:\\project\\testData\\orig3.txt F:\\project\\testData\\test8.txt F:\\project\\outCome\\ans.txt
main.exe F:\\project\\testData\\orig3.txt F:\\project\\testData\\test9.txt F:\\project\\outCome\\ans.txt
main.exe F:\\project\\testData\\orig3.txt F:\\project\\testData\\test10.txt F:\\project\\outCome\\ans.txt
*/
int main(int argc, char* argv[]){
	ios::sync_with_stdio(false);cin.tie(0);cout.tie(0); 
	PerformanceMonitor monitor;
	monitor.start();
    SetConsoleOutputCP(CP_UTF8);
    setlocale(LC_ALL, "zh-CN.UTF-8");
	initMap();
	// 检查命令行参数
    if(argc != 4){
        cout<< "formal: " << argv[0] << " <originRoad> <copyRoad> <outPutRoad>" << endl;
        return 1;
    }
    string s1=argv[1],s2=argv[2],s3=argv[3];
   	if(inPut(s1,s2)) return 1;
    ll val=check_similarity();
    db x=cal(sum1,val);
    if(outPut(x,sum1,sum2,s3))return 1;
    cout<<"________________________________________________________________________________"<<'\n'; 
    cout<<"|"<<"text1: "<<s1<<" text2: "<<s2<<"|"<<'\n';
    cout<<"|"<<"Sum of charaters in text1:"<<sum1<<"   "<<"Sum of charaters in text2 "<<sum2<<"              |"<<'\n';
    cout<<"|"<<"similarity:"<<x*(100.0)<<"%                                        "<<"                   |"<<'\n';
    cout<<"|"<<"answer has ben read in.                                            "<<"           |"<<'\n';
    cout<<"________________________________________________________________________________"<<'\n';
    monitor.stop();
    return 0;
}
