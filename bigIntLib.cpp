// Mistakes and useful things learnt
// carry when went outside lenght 1+ 999->1000
// Problem with leading zeroes - extra space
// when subtracting leading zeroes appear and we need remove them
// multiplication using recursion was not terminating because of 100 factor
// first I created functions then changed them to operators
// we can add const at the functions that do not modify b and even *this
#include<bits/stdc++.h>
using namespace std;

#ifndef ONLINE_JUDGE
#define debug(x) cerr << #x << " : " << x << endl;
#define TIME_START auto start = chrono::high_resolution_clock::now();
#define TIME_END \
    auto end = chrono::high_resolution_clock::now(); \
    cerr << "Time: " \
         << chrono::duration_cast<chrono::milliseconds>(end - start).count() \
         << " ms\n";
#else
#define debug(x)
#define TIME_START
#define TIME_END
#endif

class BigInt {
    vector<int> digits;
public:
    BigInt(string number) {
        for(int i=number.size()-1;i>=0;i--){
            digits.push_back(number[i]-'0');
        }
        while(digits.size()>1 && digits.back()==0)digits.pop_back();
    }

    string NumberToString() const{
        string curr_number;
        for(int i=digits.size()-1;i>=0;i--){
            char curr_digit = digits[i]+'0'; 
            curr_number.push_back(curr_digit);
        }
        return curr_number;
    }

    BigInt operator+(const BigInt &b) const{
        string sum="";
        int carry=0;
        int i=0;
        int n=digits.size(),m=b.digits.size();
        
        // O(max(n,m)+1);

        while(i<n || i<m || carry>0){
            int digit_sum=0;

            if(i<n)digit_sum+=digits[i];
            if(i<m)digit_sum+=b.digits[i];
            digit_sum+=carry;
            carry=digit_sum/10;
            digit_sum%=10;

            sum+=(digit_sum+'0');
            i++;
        }
        reverse(sum.begin(),sum.end());
        return BigInt(sum);
    }

    bool operator < (const BigInt &b)const{
        int n=digits.size(),m=b.digits.size();
        if(n<m)return true;
        if(n>m)return false;
        for(int i=n-1;i>=0;i--){
            if(digits[i] != b.digits[i]){
                if(digits[i] > b.digits[i])return false;
                return true;
            }
        }
        return false;
    }

    bool operator<=(const BigInt &b)const{
        int n=digits.size(),m=b.digits.size();
        if(n<m)return true;
        if(n>m)return false;
        for(int i=n-1;i>=0;i--){
            if(digits[i] != b.digits[i]){
                if(digits[i] > b.digits[i])return false;
                return true;
            }
        }
        return true;
    }

    bool operator >(const BigInt &b)const{
        return !(*this <= b );
    }

    bool operator >=(const BigInt &b)const{
        return !(*this < b);
    }

    bool operator == (const BigInt &b)const{
        return *this >= b && *this <= b;
    }

    bool operator !=(const BigInt &b)const{
        return !(*this == b);
    }

    BigInt operator - (const BigInt &b)const{
        if(*this < b){
            // can be improved later
            cout<<"subtraction gives a negative number.\n";
            return BigInt("0");
        }
        string diff="";
        int n = digits.size(),m=b.digits.size();
        int i = 0,borrow = 0;
        int digit_of_a,digit_of_b;
        while(i<n) {
            digit_of_a=digits[i];

            if(i<m){
                digit_of_b=b.digits[i];
            }else digit_of_b=0;
            ;
            if(digit_of_a-borrow >= digit_of_b){
                diff+=(digit_of_a-borrow-digit_of_b+'0');
                borrow=0;
            }else{
                diff+=(10+digit_of_a-borrow-digit_of_b+'0');
                borrow=1;
            }

            i++;
        }
        reverse(diff.begin(),diff.end());
        return BigInt(diff);
    }

    BigInt multiplyByPowerOf10(int power)const{
        // if(NumberToString()=="0") this O(n);
        //     return *this;

        if(digits.size()==1 && digits[0]==0)return *this;// this is O(1)

        BigInt ans=*this;
        reverse(ans.digits.begin(),ans.digits.end());
        for(int i=0;i<power;i++)ans.digits.push_back(0);
        reverse(ans.digits.begin(),ans.digits.end());
        return ans;
    }

    BigInt multiplyBySingeDigitNum(int b_digit)const {
        // by default b is single digit number
        if(b_digit==0)return BigInt("0");
        int n=digits.size();

        string ans="";

        int carry=0;
        int i=0;
        while(i<n || carry>0){
            int product = carry;
            if(i<n)product+=digits[i]*b_digit;
            carry=product/10;
            product%=10;
            ans+=(product+'0');
            i++;
        }
        reverse(ans.begin(),ans.end());
        return BigInt(ans);
    }

    BigInt operator * (const BigInt &b) const{
        BigInt ans("0");
        int m=b.digits.size();
        int power=0;
        for(int i=0;i<m;i++){
            BigInt curr_mul = multiplyBySingeDigitNum(b.digits[i]);
            curr_mul=curr_mul.multiplyByPowerOf10(power);
            power++;
            ans=ans+curr_mul;
        }
        return ans;
    }

    pair<string,BigInt> search(const BigInt &curr_num,const BigInt &b)const{
        int l=0,r=9;
        string ans;
        BigInt ansPdt("0");
        while(l<=r){
            int m=l+(r-l)/2;
            string curr_ans=to_string(m);
            BigInt pdt=BigInt(curr_ans)*b;
            if(pdt<= curr_num){
                ans=curr_ans;
                ansPdt=pdt;
                l=m+1;
            }else{
                r=m-1;
            }
        }
        return {ans,ansPdt};
    }

    BigInt operator / (const BigInt &b) const{
        BigInt _remainder("0");
        BigInt curr_num("0");
        string ans="";
        int m=digits.size();
        for(int i=m-1;i>=0;i--){
            string curr_digit=to_string(digits[i]);
            curr_num=curr_num+BigInt(curr_digit);
            pair<string,BigInt> qAndPdt=search(curr_num,b);
            ans+=qAndPdt.first;
            curr_num=curr_num-qAndPdt.second;
            curr_num=curr_num.multiplyByPowerOf10(1);
        }
        return BigInt(ans);
    }

    BigInt operator%(const BigInt&b)const{
        BigInt quotient=(*this/b);
        return *this - quotient*b; 
    }

    friend ostream& operator<<(ostream& out,const BigInt& x){
        out << x.NumberToString();
        return out;
    }
};

BigInt factorial(int n){
    BigInt ans("1");
    for(int i=1;i<=n;i++){
        ans=ans*BigInt(to_string(i));
    }
    return ans;
}

BigInt gcd(BigInt a, BigInt b){
    while(b != BigInt("0")){
        BigInt r = a % b;
        a = b;
        b = r;
    }
    return a;
}

BigInt power(BigInt a,int p){
    BigInt ans("1");

    while(p){
        if(p&1) ans = ans * a;
        a = a * a;
        p >>= 1;
    }

    return ans;
}

BigInt sqrt_(BigInt n){

    if(n == BigInt("0") || n == BigInt("1"))return n;// missed this edge case
    
    BigInt l("0"),r=n/BigInt("2");
    BigInt ans("0");
    while(l<=r){
        BigInt m=l+(r-l)/BigInt("2");
        if(m*m <= n){
            ans=m;
            l=m+BigInt("1");
        }else{
            r=m-BigInt("1");
        }
    }
    return ans;
}

void selfMultiply(vector<vector<BigInt>>& fib){
    BigInt a00=fib[0][0],a01=fib[0][1];
    BigInt a10=fib[1][0],a11=fib[1][1];
    fib[0][0]=a00*a00+a01*a10;
    fib[0][1]=a00*a01+a01*a11;
    fib[1][0]=a00*a10+a11*a10;
    fib[1][1]=a10*a01+a11*a11;
}
void raisePowerOfMatrix(vector<vector<BigInt>>& fib,int n){
    if(n==1)return;
    raisePowerOfMatrix(fib,n/2);
    selfMultiply(fib);
    if(n%2==1){
        BigInt a00=fib[0][0],a01=fib[0][1];
        BigInt a10=fib[1][0],a11=fib[1][1];
        fib[0][0]=a00+a01;
        fib[0][1]=a00;
        fib[1][0]=a10+a11;
        fib[1][1]=a10;
    }
}
BigInt Fib(int n){
    if(n==0)return BigInt("0");
    if(n==1)return BigInt("1");

    vector<vector<BigInt>> fib(2,vector<BigInt>(2,BigInt("1")));
    fib[1][1]=BigInt("0");
    raisePowerOfMatrix(fib,n-1);

    return fib[0][0];
}

BigInt nCr(int n,int r){
    r=min(r,n-r);

    BigInt ans("1");

    for(int i=1;i<=r;i++){
        ans = ans * BigInt(to_string(n-r+i));
        ans = ans / BigInt(to_string(i));
    }

    return ans;
}

int main(){
    TIME_START
    // string a_str,b_str;
    // cin>>a_str>>b_str;
    // BigInt a(a_str);
    // BigInt b(b_str);
    // BigInt sum_ab=a+b;
    // BigInt diff_ab=a-b;
    // BigInt mul=a*b;
    // BigInt div=a/b;
    // BigInt mod=a%b;
    // cout<<mod<<"\n";
    // BigInt factn=factorial(10000);
    // cout<<factn<<"\n";
    //BigInt pow =power(a,1000);
    // cout<<pow<<"\n";
    int n;
    cin>>n;
    BigInt fibn=Fib(n);
    // // BigInt sq_rt=sqrt_(a);
    cout<<fibn<<"\n";
    // cout<<nCr(1000,500);
    TIME_END
}
