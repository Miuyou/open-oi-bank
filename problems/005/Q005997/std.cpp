#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    long long m;
    cin >> n >> m;
    long long z = 0, c = 1;
    while (n--)
    {
        int x;
        cin >> x;
        long long t = 1;
        for (int i = x;; i /= 10)
        {
            t = t * 10 % m;
            if (i < 10)
                break;
        }
        z = (z * (t + 1) + c * x) % m;
        c = 2 * c % m;
    }
    cout << z;
}
