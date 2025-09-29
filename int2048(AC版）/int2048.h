#pragma once
#ifndef SJTU_BIGINTEGER
#define SJTU_BIGINTEGER

// Integer 1:
// 实现一个有符号的大整数类，只需支持简单的加减

// Integer 2:
// 实现一个有符号的大整数类，支持加减乘除，并重载相关运算符

// 请不要使用除了以下头文件之外的其它头文件
#include <complex>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <vector>

// 请不要使用 using namespace std;

namespace sjtu {
    class int2048 {
    private:
        static constexpr int MAX = static_cast<int>(1e9);
        void simplify();
        std::vector<int> integer;
        bool positive = true; //1——+,0——-,缺省值设置为+;
        // todo
    public:
        // 构造函数
        int2048() = default;
        int2048(long long);
        int2048(const std::string &);
        int2048(const int2048 &);

        // 以下给定函数的形式参数类型仅供参考，可自行选择使用常量引用或者不使用引用
        // 如果需要，可以自行增加其他所需的函数
        // ===================================
        // Integer1
        // ===================================

        // 读入一个大整数
        void read(const std::string &);

        // 输出储存的大整数，无需换行
        void print() const;

        // 加上一个大整数
        int2048 &add(const int2048 &);
        // 返回两个大整数之和
        friend int2048 add(const int2048 &, const int2048 &);

        // 减去一个大整数
        int2048 &minus(const int2048 &);
        // 返回两个大整数之差
        friend int2048 minus(const int2048 &, const int2048 &);

        // ===================================
        // Integer2
        // ===================================

        int2048 operator+() const;
        int2048 operator-() const;

        int2048 &operator=(const int2048 &) = default;

        int2048 &operator+=(const int2048 &);
        friend int2048 operator+(const int2048 &, const int2048 &);

        int2048 &operator-=(const int2048 &);
        friend int2048 operator-(const int2048 &, const int2048 &);

        int2048 &operator*=(const int2048 &);
        friend int2048 operator*(const int2048 &, const int2048 &);

        int2048 &operator/=(const int2048 &);



        friend int2048 operator/(const int2048 &, const int2048 &);

        int2048 &operator%=(const int2048 &);
        friend int2048 operator%(const int2048 &, const int2048 &);

        friend std::istream &operator>>(std::istream &, int2048 &);
        friend std::ostream &operator<<(std::ostream &, const int2048 &);

        friend bool operator==(const int2048 &, const int2048 &);
        friend bool operator!=(const int2048 &, const int2048 &);
        friend bool operator<(const int2048 &, const int2048 &);
        friend bool operator>(const int2048 &, const int2048 &);
        friend bool operator<=(const int2048 &, const int2048 &);
        friend bool operator>=(const int2048 &, const int2048 &);
        friend void move(int2048 &b);
        friend void move_(int2048 &b);
        friend int2048 abs(const int2048&);
        friend int2048 mul(const int2048&, const int&);
    };
} // namespace sjtu

#endif

#include <iomanip>


namespace sjtu {
    const double PI = std::acos(-1);

    void int2048::simplify() {
        while (!(integer.empty() || integer.back())) {
            integer.pop_back();
        }
    }

    int2048::int2048(const std::string &aa) {
        std::string a;
        for (const auto& t : aa)
            if (t != ' ' && t != '\t')
                a += t;
        if (a[0] == '+' || a[0] == '-') {
            *this = int2048(a.substr(1));
            this->positive = a[0] == '+';
            return ;
        }
        positive = true;
        int j = static_cast<int>(a.size());
        const int p = j / 9 + 1;
        integer.resize(p, 0);
        for (int o = 0; o < p; o++) {
            const int r = j - o * 9;
            int l = std::max(r - 9, 0);
            if (r > l)
                integer[o] = stoi(a.substr(l, r - l));
        }
        this->simplify();
    }

    int2048::int2048(long long a): int2048(std::to_string(a)) {}

    int2048::int2048(const int2048 &a) {
        *this = a;
    }

    void int2048::read(const std::string &a) {
        *this = int2048(a);
    }

    void int2048::print() const {
        std::cout << *this;
    }

    bool operator==(const int2048 &a, const int2048 &b) {
        return a <= b&&a >= b;
    }

    bool operator!=(const int2048 &a, const int2048 &b) {
        return !(a == b);
    }

    int2048 int2048::operator+() const {
        return *this;
    }

    int2048 int2048::operator-() const {
        int2048 a = *this;
        a.positive ^= 1;
        return a;
    }

    int2048 operator+(const int2048 &a, const int2048 &b) {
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
            bool ok = false;
            for (int i = maxn - 1; i >= 0; i--) {
                if (tmp_a.integer[i] > tmp_b.integer[i]) {
                    ok = true;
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
                    ok = true;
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
                tmp.integer[0] = 0;
            }
        }
        tmp.simplify();
        return tmp;
    }

    int2048 &int2048::operator+=(const int2048 &a) {
        return *this = *this + a;
    }

    int2048 operator-(const int2048 &a, const int2048 &b) {
        return a + -b;
    }

    int2048 &int2048::operator-=(const int2048 &a) {
        return *this = *this - a;
    }

    int2048 &int2048::add(const int2048 &a) {
        return *this += a;
    }

    int2048 &int2048::minus(const int2048 &a) {
        return *this -= a;
    }

    int2048 add(const int2048 &a, const int2048 &b) {
        return a + b;
    }

    int2048 minus(const int2048 &a, const int2048 &b) {
        return a - b;
    }

    //位逆序置换，将a的每一位换到它的位逆序数。比如五位的计算需要10011->11001
    void change(std::vector<std::complex<double> > &a, const int len) {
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
        if (a == 0 || b == 0) {
            return 0;
        }
        const int m = static_cast<int>(a.integer.size() + b.integer.size()) * 3;
        int p = 1;
        for (; p < m; p *= 2) {}
        std::vector<std::complex<double> > tmp_a(p);
        int I = 0;
        for ( int o : a.integer) {
            tmp_a[I++] += 1.0 * (o % 1000);
            o /= 1000;
            tmp_a[I++] += 1.0 * (o  % 1000);
            o /= 1000;
            tmp_a[I++] += 1.0 * o;
        }
        I = 0;
        for (int o : b.integer) {
            tmp_a[I++] += std::complex<double>({0, 1.0 * (o % 1000)});
            o /= 1000;
            tmp_a[I++] += std::complex<double>({0, 1.0 * (o % 1000)});
            o /= 1000;
            tmp_a[I++] += std::complex<double>({0, 1.0 * o });
        }
        tmp_a.resize(p, {0, 0});
        fft(tmp_a, p, 1);
        for (int i = 0; i < p; i++) {
            tmp_a[i] *= tmp_a[i];
        }//(A+Bi)²=A²-B²+2ABi，实部A和虚部B分别进行了fft之后进行复数乘法,保证了虚部就是我的所求的AB，此后只需要将AB逆运算ifft就行
        fft(tmp_a, p, -1);
        int2048 tmp;
        long long carry = 0;
        if (a.positive != b.positive) {
            tmp.positive = false;
        }
        tmp.integer.resize(p / 3 + 2);
        for (int i = 0, k = 0; i < p ; k ++) {
            __int128 re = carry;
            for (int pw = 1; pw < 1e9 && i < p; i++) {
                re += pw*static_cast<__int128>(round(tmp_a[i].imag() / 2.0));
                pw *= 1e3;
            }//乘三次（三位数字变成re并且存到tmp.integer中，如果进行到最后剩下的一位到两位，那么i<p的判断条件就会发力
            carry = static_cast<long long>( re / int2048::MAX);
            tmp.integer[k] = static_cast<int>(re % int2048::MAX);
        }
        tmp.simplify();
        return tmp;
    }

    int2048 &int2048::operator*=(const int2048 &a) {
        return *this = *this * a;
    }

    bool operator<(const int2048 &a, const int2048 &b) {
        int p_a = a.positive ? 1 : -1, p_b = b.positive ? 1 : -1;
        if (a.integer.empty())
            p_a = 0;
        if (b.integer.empty())
            p_b = 0; //特判空int2048=0
        if (p_a != p_b)
            return p_a < p_b;
        if (!p_a)
            return false;//经过上边的语句，符号绝对相同，那么p_a=0，则必须有p_b=0
        if (p_a > 0) {
            if (a.integer.size() != b.integer.size()) {
                return a.integer.size() < b.integer.size();
            }
            for (int i = static_cast<int>(a.integer.size()) - 1; i >= 0; i--) {
                if (a.integer[i] != b.integer[i]) {
                    return a.integer[i] < b.integer[i];
                }
            }
            return false;
        }
        if (a.integer.size() != b.integer.size()) {
            return a.integer.size() > b.integer.size();
        }
        for (int i = static_cast<int>(a.integer.size()) - 1; i >= 0; i--) {
            if (a.integer[i] != b.integer[i]) {
                return a.integer[i] > b.integer[i];
            }
        }
        return false;
    }
    bool operator>(const int2048 &a, const int2048 &b) {
        return b < a;
    }

    bool operator<=(const int2048 &a, const int2048 &b) {
        return !(a > b);
    }

    bool operator>=(const int2048 &a, const int2048 &b) {
        return !(a < b);
    }

    int2048 abs(const int2048 &a) {
        auto c = a;
        c.positive = true;
        return c;
    }

    void move(int2048 &b) {
        for (int o = 0; o + 1 < b.integer.size(); o++) {
            b.integer[o] = b.integer[o + 1];
        }
        b.integer.pop_back();
    }

    void move_(int2048 &b) {
        b.integer.push_back(0);
        for (int o = static_cast<int>(b.integer.size()) - 1; o >= 1; o--) {
            b.integer[o] = b.integer[o - 1];
        }
        b.integer[0] = 0;
    }

    int2048 mul(const int2048 &a, const int &b) {
        int2048 tmp;
        int carry = 0;
        for (const int &i : a.integer) {
            tmp.integer.push_back(static_cast<int>((carry + 1ll * b*i) % int2048::MAX));
            carry = static_cast<int>((carry + 1ll * b*i) / int2048::MAX);
        }
        if (carry != 0) {
            tmp.integer.push_back(carry);
        }
        tmp.simplify();
        return tmp;
    }

    int2048 operator/(const int2048 &a, const int2048 &b) {
        if (a.integer.empty()) {
            return 0;
        }//特判a是零的情况
        int2048 tmp_a = abs(a), tmp_b = abs(b), tmp;
        if (a.positive != b.positive) {
            tmp.positive = false;
        } else {
            tmp.positive = true;
        }
        const int j = static_cast<int>(tmp_a.integer.size()) - static_cast<int>(tmp_b.integer.size());
        while (tmp_b.integer.size() != tmp_a.integer.size())
            move_(tmp_b);
        tmp.integer.resize(j + 1, 0);
        for (int o = j ; o >= 0; o--) {
            int l = 0, r = int2048::MAX - 1;
            while (l != r) {
                if (int mid = l + r + 1 >> 1; mul(tmp_b, mid) > tmp_a) {
                    r = mid - 1;
                } else {
                    l = mid;
                }
            }
            tmp_a -= mul(tmp_b, l);
            tmp.integer[o] = l;
            move(tmp_b);
        }
        tmp.simplify();
        if (!b.positive && a.positive && tmp * b < a) {
            tmp -= 1;
        }
        if (!a.positive && b.positive && tmp * b > a) {
            tmp -= 1;
        }//特判符号不同以保证从向零取整转换成向下取整
        tmp.simplify();
        return tmp;
    }

    int2048 &int2048::operator/=(const int2048 &a) {
        return *this = *this / a;
    }

    int2048 operator%(const int2048 &a, const int2048 &b) {
        return a - a / b * b;
    }

    int2048 &int2048::operator%=(const int2048 &a) {
        return *this = *this % a;
    }

    std::istream &operator>>(std::istream &is, int2048 &a) {
        std::string stri;
        is >> stri;
        a = int2048(stri);
        return is;
    };

    std::ostream &operator<<(std::ostream &os, const int2048 &a) {
        if (a.integer.empty()) {
            return os << '0';
        }//特判空int2048=0
        if (!a.positive) {
            os << '-';
        }
        os << a.integer.back() << std::setfill('0');
        for (int i = static_cast<int>(a.integer.size()) - 2; i >= 0; i--) {
            os << std::setw(9) << a.integer[i] ;
        }
        return os;
    };
} // namespace sjtu
