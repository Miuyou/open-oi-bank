#include <bits/stdc++.h>
using namespace std;
int main()
{
    string s;
    cin >> s;
    string t = s;
    int n = s.size();
    for (int i = 0; i < n / 2; ++i)
        t[n - 1 - i] = t[i];
    if (t <= s)
    {
        int i = (n - 1) / 2;
        while (i >= 0 && t[i] == '9')
            t[i--] = '0';
        if (i < 0)
        {
            cout << 1 << string(n - 1, '0') << 1;
            return 0;
        }
        t[i]++;
        for (int j = 0; j < n / 2; ++j)
            t[n - 1 - j] = t[j];
    }
    cout << t;
}
