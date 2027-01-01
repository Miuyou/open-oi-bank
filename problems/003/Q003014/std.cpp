#include <bits/stdc++.h>
using namespace std;
int power(int x, long long k, int m)
{
    int ans = 1 % m;
    x %= m;
    while (k)
    {
        if (k & 1)
            ans = 1LL * ans * x % m;
        x = 1LL * x * x % m;
        k >>= 1;
    }
    return ans;
}
struct Num
{
    int x, e;
    bool zero;
};
Num read(int p)
{
    string s;
    cin >> s;
    Num a = {0, 0, true};
    for (char c : s)
    {
        int d = c - '0';
        a.x = (10LL * a.x + d) % p;
        a.e = (10LL * a.e + d) % (p - 1);
        if (d)
            a.zero = false;
    }
    return a;
}
int calc(Num a, Num b, int p)
{
    if (b.zero)
        return 1;
    if (!a.x)
        return 0;
    return power(a.x, b.e, p);
}
int main()
{
    int p;
    cin >> p;
    Num a = read(p), b = read(p);
    cout << (calc(a, b, p) - calc(b, a, p) + p) % p << '\n';
}
