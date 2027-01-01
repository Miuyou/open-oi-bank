#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, k;
    cin >> n >> k;
    int x = n, s = 0;
    while (x > 0)
    {
        int d = x % 10;
        if (d == k)
            break;
        x /= 10;
        s += d;
    }
    cout << x << " " << s << " ";
    x = n;
    s = 0;
    while (x > 0)
    {
        int d = x % 10;
        x /= 10;
        if (d == k)
            continue;
        s += d;
    }
    cout << s << "\n";
}
