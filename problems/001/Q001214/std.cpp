#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, l, r, d;
    cin >> n >> l >> r >> d;
    if (l == r)
        cout << "END 0";
    else if (l == n)
        cout << "OUT 0";
    else if (d == 0)
        cout << "LOOP";
    else if ((r - l) % d == 0 && (r - l) / d > 0)
        cout << "END " << (r - l) / d;
    else if (d > 0)
        cout << "OUT " << (n - 1 - l) / d + 1;
    else
        cout << "OUT " << l / (-d) + 1;
}
