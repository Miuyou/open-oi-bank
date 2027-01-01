#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, a, b, s;
    cin >> n >> a >> b >> s;
    s -= n * b;
    if (a == b)
    {
        cout << (s ? 0 : n + 1);
        return 0;
    }
    long long x = s / (a - b);
    cout << (s % (a - b) == 0 && x >= 0 && x <= n);
}
