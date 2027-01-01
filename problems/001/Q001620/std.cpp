#include <bits/stdc++.h>
using namespace std;
int main()
{
    string s;
    cin >> s;
    int n = s.size(), p[10];
    fill(p, p + 10, -1);
    for (int i = 0; i < n; ++i)
        p[s[i] - '0'] = i;
    for (int i = 0; i < n; ++i)
    {
        for (int j = (i == 0); j < s[i] - '0'; ++j)
        {
            if (p[j] <= i)
                continue;
            swap(s[i], s[p[j]]);
            cout << s;
            return 0;
        }
    }
    cout << s;
}
