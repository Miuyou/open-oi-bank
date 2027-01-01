#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
string s;
long long sum[N], mul[N];
int p, n;
long long number()
{
    long long x = 0;
    while (p < n && s[p] >= '0' && s[p] <= '9')
    {
        x = x * 10 + s[p] - '0';
        ++p;
    }
    return x;
}
int main()
{
    cin >> s;
    n = s.size();
    int t = 0;
    long long ans = 0;
    while (p < n)
    {
        if (s[p] == ')')
        {
            ans = sum[t] + mul[t] * ans;
            --t;
            ++p;
            continue;
        }
        int sign = 1;
        if (s[p] == '+' || s[p] == '-')
        {
            if (s[p] == '-')
                sign = -1;
            ++p;
        }
        long long k = 1, f = 0;
        if (s[p] != '(')
        {
            f = number();
            if (s[p] == '*')
            {
                k = f;
                ++p;
                if (s[p] != '(')
                    f = number();
            }
        }
        if (s[p] == '(')
        {
            sum[++t] = ans;
            mul[t] = sign * k;
            ans = 0;
            ++p;
            continue;
        }
        ++p;
        long long v = (12 * f + number()) * 64;
        if (p < n && s[p] == ':')
        {
            ++p;
            long long a = number();
            ++p;
            long long b = number();
            v += a * (64 / b);
        }
        ans += sign * k * v;
    }
    if (ans < 0)
    {
        cout << "-";
        ans = -ans;
    }
    cout << ans / 768 << ":" << setfill('0') << setw(2) << ans / 64 % 12;
    int r = ans % 64;
    if (r)
    {
        int g = gcd(r, 64);
        cout << ":" << r / g << "/" << 64 / g;
    }
}
