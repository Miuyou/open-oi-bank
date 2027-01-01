#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, m;
    cin >> n >> m;
    long long cnt = 1, c = 0, s = 0;
    for (int k = n - 1; k >= 1; --k)
    {
        cnt = cnt * (k + 1) % m;
        long long t = (cnt + m - 1) % m;
        c += t;
        if (k == 1 || k % 2 == 0)
            s += t;
    }
    cout << c % m << " " << s % m << "\n";
}
