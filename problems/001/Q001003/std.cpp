#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long w, p, b;
    cin >> w >> p >> b;
    if (b == 0)
    {
        cout << "0 0";
        return 0;
    }
    long long k = (p + b - 1) / w - p / w + 1;
    cout << k << ' ' << k * w - b;
}
