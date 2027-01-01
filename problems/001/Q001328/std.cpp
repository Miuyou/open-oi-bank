#include <bits/stdc++.h>
using namespace std;
int a[100005];

int main()
{
    int n, p, d;
    cin >> n >> p >> d;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    int *cur = a + p - 1;
    int t = p + d;
    if (t == n + 1)
        cout << "END";
    else if (t < 1 || t > n)
        cout << "OUT";
    else
        cout << t << ' ' << *(cur + d);
}
