#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    long long k;
    string a;
    cin >> n >> k >> a;
    string b = a;
    int d = 1 % n;
    while (k)
    {
        if (k & 1)
        {
            for (int i = 0; i < n; ++i)
                b[i] = '0' + (a[i] != a[(i + d) % n]);
            a.swap(b);
        }
        d = 2 * d % n;
        k >>= 1;
    }
    cout << a;
}
