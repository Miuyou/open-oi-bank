#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 5;
long long a[N], c[N];
int main()
{
    int n;
    long long B;
    cin >> n >> B;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    c[1] = max(a[1], B);
    if (a[1] < B)
        cout << 0 << " " << a[1] << " 0 " << c[1] << "\n";
    else
        cout << "1 -1 -1 " << c[1] << "\n";
    for (int i = 2; i <= n; ++i)
    {
        int l;
        cin >> l;
        int r = i - l;
        long long x = -1, y = -1;
        if (a[i] <= a[l] + a[r] - 2)
        {
            x = max(0LL, a[i] - a[r] + 1);
            y = a[i] - x;
        }
        c[i] = max(a[i], c[l] + c[r] - 1);
        cout << (a[i] > i * (B - 1)) << " " << x << " " << y << " " << c[i] << "\n";
    }
}
