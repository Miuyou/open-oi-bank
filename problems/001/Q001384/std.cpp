#include <bits/stdc++.h>
using namespace std;
long long t[1000010];
int main()
{
    int n, q;
    long long s = 0;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        s += x;
        t[i] = t[i - 1] + s;
    }
    while (q--)
    {
        int k;
        cin >> k;
        cout << t[n] - t[k - 1] - t[n - k] << "\n";
    }
}
