#include "int2048.h"

#include <iomanip>

    const double PI = std::acos(-1);

namespace sjtu {

    void int2048::simplify() {
        while (!integer.empty() && !integer.back()) {
            integer.pop_back();
        }
    }
    std::string int2048::pop_zero(const std::string &a) {
        int j=static_cast<int>(a.size());
        if(a[0]=='+'||a[0]=='-') {
            for(int i=1;i<j;i++) {
                if(a[i]!='0') {
                    return a[0]+a.substr(i,j-i);
                }
            }
            return "0";
        }
        for(int i=0;i<j;i++) {
            if(a[i]!='0') {
                return a.substr(i,j-i);
            }
        }
        return "0";
    }

    int2048::int2048(const std::string &a) {
        if (const std::string tmp=pop_zero(a); tmp[0] != '+' && tmp[0] != '-') {
            positive = true;
            int j = static_cast<int>(tmp.size());
            const int p = j / 9;
            if (j % 9 == 0) {
                integer.resize(p);
            } else {
                integer.resize(p + 1);
                integer[p] = stoi(tmp.substr(0, j % 9));
            }
            for (int o = 0; o < p; o++) {
                integer[o] = stoi(tmp.substr(j - 9 - o * 9, 9));
            }
        } else {
            if (tmp[0] == '-') {
                positive = false;
            } else {
                positive = true;
            }
            int j = static_cast<int>(tmp.size());
            int p = (j - 1) / 9;
            if (j % 9 == 1) {
                integer.resize(p);
            }else if(j%9==0) {
                integer.resize(p + 1);
                integer[p] = stoi(tmp.substr(1, 8));
            }else {
                integer.resize(p + 1);
                integer[p] = stoi(tmp.substr(1, j % 9 - 1));
            }
            for (int o = 0; o < p; o++) {
                integer[o] = stoi(tmp.substr(j - 9 - o * 9, 9));
            }
        }
        this->simplify();
    }

    int2048::int2048(long long a): int2048(std::to_string(a)){}

    int2048::int2048(int a):int2048(std::to_string(a)) {}

    int2048::int2048(const int2048 &a) {
        *this = a;
    }

    void int2048::read(const std::string &a) {
        *this = int2048(a);
    }

    void int2048::print_with_zero(int a) {
        for (int i = 8, r1 = 10; i >= 0; i--, r1 *= 10) {
            if (a / r1 == 0) {
                for (int o = 0; o < i; o++) {
                    std::cout << '0';
                }
                break;
            }
        }
        std::cout << a;
    }

    void int2048::print() const {
        if(this->integer.size()==0) {
            std::cout<<'0';
            return;
        }
        if (!this->positive) {
            std::cout << '-';
        }
        int j = static_cast<int>(this->integer.size());
        std::cout << integer[j - 1];
        for (int o = j - 2; o >= 0; o--) {
            print_with_zero(integer[o]);
        }
    }

    bool operator==(const int2048 &a, const int2048 &b) {
        if (a.positive == b.positive && a.integer.size() == b.integer.size()) {
            const int maxn = static_cast<int>(a.integer.size());
            for (int o = 0; o < maxn; o++) {
                if (a.integer[o] != b.integer[o]) {
                    return false;
                }
            }
            return true;
        }
        return false;
    }

    bool operator!=(const int2048 &a, const int2048 &b) {
        if (a == b) {
            return false;
        }
        return true;
    }

    int2048 int2048::operator+() const {
        return *this;
    }

    int2048 int2048::operator-() const {
        int2048 a = *this;
        if(a.integer.size()==1&&a.integer[0]==0) {
            return a;
        }
        a.positive = !a.positive;
        return a;
    }

    int2048 operator+(const int2048 &a, const int2048 &b) {
        if(a.integer.empty()||a==0) {
            return b;
        }
        if(b.integer.empty()||b==0) {
            return a;
        }
        int2048 tmp;
        int2048 tmp_a, tmp_b;
        tmp_b = b, tmp_a = a;
        const int max1 = static_cast<int>(a.integer.size());
        const int max2 = static_cast<int>(b.integer.size());
        const int maxn = std::max(max1, max2) + 1;
        tmp.integer.resize(maxn);
        tmp_a.integer.resize(maxn);
        tmp_b.integer.resize(maxn);
        if (a.positive == b.positive) {
            tmp.positive = a.positive;
            int carry = 0;
            for (int i = 0; i < maxn; i++) {
                tmp.integer[i] = (tmp_a.integer[i] + tmp_b.integer[i] + carry) % int2048::MAX;
                carry = (tmp_a.integer[i] + tmp_b.integer[i] + carry) / int2048::MAX;
            }
        } else {
            bool ok=false;
            for (int i = maxn - 1; i >= 0; i--) {
                if (tmp_a.integer[i] > tmp_b.integer[i]) {
                    ok=true;
                    tmp.positive = a.positive;
                    int lend = 0;
                    for (int p = 0; p < maxn; p++) {
                        if (tmp_a.integer[p] - lend < tmp_b.integer[p]) {
                            tmp.integer[p] = int2048::MAX + tmp_a.integer[p] - lend - tmp_b.integer[p];
                            lend = 1;
                        } else {
                            tmp.integer[p] = tmp_a.integer[p] - lend - tmp_b.integer[p];
                            lend = 0;
                        }
                    }
                    break;
                }
                if (tmp_a.integer[i] < tmp_b.integer[i]) {
                    ok=true;
                    tmp.positive = b.positive;
                    int lend = 0;
                    for (int p = 0; p < maxn; p++) {
                        if (tmp_b.integer[p] - lend < tmp_a.integer[p]) {
                            tmp.integer[p] = int2048::MAX + tmp_b.integer[p] - lend - tmp_a.integer[p];
                            lend = 1;
                        } else {
                            tmp.integer[p] = tmp_b.integer[p] - lend - tmp_a.integer[p];
                            lend = 0;
                        }
                    }
                    break;
                }
            }
            if (!ok) {
                tmp.positive = true;
                tmp.integer[0]=0;
            }
        }
        tmp.simplify();
        return tmp;
    }

    int2048 &int2048::operator+=(const int2048 &a) {
        *this = *this + a;
        return *this;
    }

    int2048 operator-(const int2048 &a, const int2048 &b) {
        return a + (-b);
    }

    int2048 &int2048::operator-=(const int2048 &a) {
        *this = *this - a;
        return *this;
    }

    int2048 &int2048::add(const int2048 &a) {
        *this += a;
        return *this;
    }

    int2048 &int2048::minus(const int2048 &a) {
        *this-=a;
        return *this;
    }

    int2048 add(const int2048 &a, const int2048 &b) {
        return a + b;
    }

    int2048 minus(const int2048 &a, const int2048 &b) {
        return a - b;
    }

    //位逆序置换，将a的每一位换到它的位逆序数。比如五位的计算需要10011->11001
    void change(std::vector<std::complex<double> > &a, int len) {
        int rev[len];
        for (int i = 0; i < len; i++) {
            rev[i] = i;
        }
        for (int i = 0; i < len; ++i) {
            rev[i] = rev[i >> 1] >> 1;
            if (i & 1) {
                rev[i] |= len >> 1;
            } //如果是奇数，则在最后一位补1（数组最大位是n个1，那么len就是第n+1位上是1，其余全是0，那么len>>1就是在第n位上为1，那么或运算之后就在第n位上补了1）
        } //右移得到左边数起n-1位值，由于这个值的翻转之前就被计算过，所以可以直接拿翻转值，再右移相当于在对称之后补偿了右边那次右移的影响（首次右移，反转之后相当于左移一位，再向右移就抵消了影响）
        for (int i = 0; i < len; ++i) {
            if (i < rev[i]) {
                swap(a[i], a[rev[i]]);
            }
        } //比如0，1，2，3，4，5，6，7->0，4，2，6，1，5，3，7;数字之间的置换只有可能是一一对应的，比如4和1置换，因为1的二进制翻转仅仅有可能变成4，同理4也仅可能变成1,为了防止重复翻转，只在i比较小（小于翻转后的二进制数）的时候swap。
    }

    //op=1——fft,op=-1——ifft;
    void fft(std::vector<std::complex<double> > &a, int len, int op) {
        change(a, len);
        for (int h = 2; h <= len; h <<= 1) {
            // 从分解到2开始做2的单位根，之后下一个循环合并四个做4的单位根，以此类推
            std::complex<double> wn(cos(2 * PI / h), sin(2 * PI / h)); // 计算当前h的单位根
            for (int j = 0; j < len; j += h) {
                //比如在两位一合并，那么就两位一循环即可，四位一合并就从0开始每次加4，以此类推
                std::complex<double> w(1, 0); // 计算当前单位复根
                for (int k = j; k < j + h / 2; k++) {
                    //比如现在是同时合并4个位置，那么这个循环就要做两次，也就是1、3位以及2、4位
                    std::complex<double> u = a[k];
                    std::complex<double> t = w * a[k + h / 2]; //那么1、3位分别可以用原本1、3位的加减法表示，2、4位同理，但是要注意算2、4的时候比1、3多乘一个现在已知的wn
                    a[k] = u + t; // 这就是把两部分的结果加起来
                    a[k + h / 2] = u - t;
                    w = w * wn;
                }
            }
        }
        if (op == -1) {
            for (int i = 1; i < len / 2; i++) {
                std::swap(a[i], a[len - i]);
            } //翻转后n-1位，wn的-1次单位根就是n-1次，那么本质上矩阵转化之后应当翻转到最后。
            for (int i = 0; i < len; i++) {
                a[i] /= len;
            } //最后再除以系数len完成最终的变换
        }
    }

    //originated from OI WIKI
    int2048 operator*(const int2048 &a, const int2048 &b) {
        if(a==0||b==0) {
            return 0;
        }
        const int m = static_cast<int>(a.integer.size()+b.integer.size())*3;
        int p = 1;
        for (;p<m; p *= 2) {}
        std::vector<std::complex<double> > tmp_a(p);
        int I=0;
        for ( int o : a.integer) {
            tmp_a[I++]+=1.0 * (o % 1000);o/=1000;
            tmp_a[I++]+=1.0 * (o  % 1000);o/=1000;
            tmp_a[I++]+=1.0 * o;
        }
        I=0;
        for (int o:b.integer) {
            tmp_a[I++]+=std::complex<double>({0,1.0 * (o % 1000)});o/=1000;
            tmp_a[I++]+=std::complex<double>({0,1.0 * (o % 1000)});o/=1000;
            tmp_a[I++]+=std::complex<double>({0,1.0 * o });
        }
        tmp_a.resize(p);
        fft(tmp_a, p, 1);
        for (int i=0; i < p; i++) {
            tmp_a[i] *= tmp_a[i];
        }
        fft(tmp_a, p, -1);
        int2048 tmp;
        long long carry = 0;
        if (a.positive != b.positive) {
            tmp.positive = false;
        }
        tmp.integer.resize(p/3 + 2);
        for (int i = 0, k = 0; i<p ; k ++) {
            __int128 re = carry;
            for(int pw=1;pw<1e9&&i<p;i++) {
                re+=pw*static_cast<__int128>(round(tmp_a[i].imag()/2.0));
                pw*=1e3;
            }
            carry =static_cast<long long>( re / int2048::MAX);
            tmp.integer[k] = static_cast<int>(re % int2048::MAX);
        }
        tmp.simplify();
        return tmp;
    }

    int2048 &int2048::operator*=(const int2048 &a) {
        *this = *this * a;
        return *this;
    }

    bool operator<(const int2048 &a, const int2048 &b) {
        if(a.positive==1&&b==0) {
            return false;
        }
        if(a.positive==0&&b==0) {
            return true;
        }
        if(a==0&&b.positive==0) {
            return false;
        }
        if(a==0&&b.positive==1) {
            return true;
        }
        if(a==0&&b==0) {
            return false;
        }
        if (a.positive == 1 && b.positive == 0) {
            return false;
        }
        if (a.positive == 0 && b.positive == 1) {
            return true;
        }
        if (a.positive == 1 && b.positive == 1) {
            if (a.integer.size() < b.integer.size()) {
                return true;
            }
            if (a.integer.size() > b.integer.size()) {
                return false;
            }
            for (int i = static_cast<int>(a.integer.size())-1; i >= 0; i--) {
                if (a.integer[i] < b.integer[i]) {
                    return true;
                }
                if (a.integer[i] > b.integer[i]) {
                    return false;
                }
            }
            return false;
        }
        if (a.positive == 0 && b.positive == 0) {
            if (a.integer.size() < b.integer.size()) {
                return false;
            }
            if (a.integer.size() > b.integer.size()) {
                return true;
            }
            for (int i = static_cast<int>(a.integer.size())-1; i >= 0; i--) {
                if (a.integer[i] < b.integer[i]) {
                    return false;
                }
                if (a.integer[i] > b.integer[i]) {
                    return true;
                }
            }
            return false;
        }
        return false;
    }
    bool operator>(const int2048 &a, const int2048 &b) {
       return b<a;
    }

    bool operator<=(const int2048 &a, const int2048 &b) {
        return !(a > b);
    }

    bool operator>=(const int2048 &a, const int2048 &b) {
        return !(a < b);
    }

    int2048 abs(const int2048 &a) {
        auto c=a;
        c.positive = true;
        return c;
    }

    void thorough_move(int2048 &b, const int num_a, const int num_b) {\
        if(num_b==num_a) {
            return;
        }
        for (int o = num_b - 1; o >= 0; o--) {
            b.integer[num_a - num_b + o] = b.integer[o];
            b.integer[o] = 0;
        }
    }

    void move(int2048 &b, const int num_b) {
        for (int o = 0; o < num_b; o++) {
            b.integer[o] = b.integer[o + 1];
        }
        b.integer[num_b] = 0;
    }

    int2048 operator/(const int2048 &a, const int2048 &b) {
        if(a.integer.empty()) {
            return 0;
        }
        bool ok=0;
        int2048 tmp_a = abs(a);
        int2048 tmp_b = abs(b);
        int2048 tmp;
        if (tmp_a < tmp_b) {
            ok=1;
        }
        if(!ok) {
            if (a.positive != b.positive) {
                tmp.positive = false;
            } else {
                tmp.positive = true;
            }
            int j = static_cast<int>(tmp_a.integer.size());
            int p = static_cast<int>(tmp_b.integer.size());
            tmp_b.integer.resize(j);
            tmp.integer.resize(j - p+1);
            thorough_move(tmp_b, j, p);
            for (int o = j - p ; o >= 0; o--) {
                if (tmp_a < tmp_b) {
                    tmp.integer[o] = 0;
                    move(tmp_b, p--);
                    continue;
                }
                int l = 1, r = int2048::MAX - 1;
                int2048 h;
                while (l != r) {
                    int mid = (l + r + 1) / 2;
                    h = tmp_b * mid;
                    if (h > tmp_a) {
                        r = mid - 1;
                    } else {
                        l = mid;
                    }
                }
                tmp_a -= h;
                tmp.integer[o] = l;
                if(o!=0){
                    move(tmp_b, p--);
                }
            }
            tmp.simplify();
        }
        if(!b.positive&&a.positive) {
            if(tmp*b<a) {
                tmp-=1;
            }
        }
        if(!a.positive&&b.positive) {
            if(tmp*b>a) {
                tmp-=1;
            }
        }
        return tmp;
    }

    int2048 &int2048::operator/=(const int2048 &a) {
        *this = *this / a;
        return *this;
    }

    int2048 operator%(const int2048 &a, const int2048 &b) {
        int2048 p = a / b;
        return a - p * b;
    }

    int2048 &int2048::operator%=(const int2048 &a) {
        *this = *this % a;
        return *this;
    }

    std::istream &operator>>(std::istream &is, int2048 &a) {
        std::string stri;
        is>>stri;
        a=int2048(stri);
        return is;
    };

    int add_zero(const int &a) {
        for (int i = 8, r1 = 10; i >= 0; i--, r1 *= 10) {
            if (a / r1 == 0) {
                return i;
            }
        }
        return 9;
    }

    std::ostream &operator<<(std::ostream &os, const int2048 &a) {
        if(a.integer.empty()) {
            return os<<'0';
        }
        if (!a.positive) {
            os << '-';
        }
        os<<a.integer.back()<<std::setfill('0');
        for (int i = static_cast<int>(a.integer.size()) - 2; i >= 0; i--) {
           os << std::setw(9)<<a.integer[i] ;
        }
        return os;
    };
} // namespace sjtu
