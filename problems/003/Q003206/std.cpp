#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long a[4], b[4];
    for (int i = 0; i < 4; ++i)
        cin >> a[i];
    for (int i = 0; i < 4; ++i)
        cin >> b[i];
    int j = 0;
    while (!a[j])
        ++j;
    long long s = 0;
    bool parallel = true;
    for (int i = 0; i < 3; ++i)
    {
        s += a[i] * b[i];
        if (a[j] * b[i] != b[j] * a[i])
            parallel = false;
    }
    if (parallel)
        cout << (a[j] * b[3] == b[j] * a[3] ? "SAME" : "PARALLEL");
    else
        cout << (s == 0 ? "RIGHT" : "OBLIQUE");
}
