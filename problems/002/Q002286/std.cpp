#include <bits/stdc++.h>
using namespace std;
const int N = 6005;
long long f[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 2; i <= n; ++i)
    {
        int a;
        cin >> a;
        long long t = f[i - 1];
        for (int j = 2; j * 2 <= i; ++j)
            t = min(t, max(f[j], f[i - j]));
        f[i] = t + a;
    }
    cout << f[n];
}
