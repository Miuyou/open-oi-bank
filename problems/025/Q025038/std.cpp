#include <bits/stdc++.h>
using namespace std;
const long long P = 1000000007;
int k;

long long power(long long a, long long b)
{
    long long ans = 1;
    for (; b; b >>= 1)
    {
        if (b & 1)
            ans = ans * a % P;
        a = a * a % P;
    }
    return ans;
}

long long f(int i, int z)
{
    if (z < k)
        return 0;
    long long a = 1, b = 1;
    for (int j = 0; j < k; ++j)
    {
        a = a * (z - j) % P;
        b = b * (i - j) % P;
    }
    return a * power(b, P - 2) % P;
}

int main()
{
    int n, t;
    string s;
    cin >> n >> k >> t >> s;
    int a = count(s.begin(), s.begin() + t, '0');
    int b = count(s.begin() + t, s.end(), '0');
    long long x = f(t, a), y = f(n, a + b);
    cout << (1 - x - y + x * f(n, t + b) + 2 * P) % P << '\n';
}
