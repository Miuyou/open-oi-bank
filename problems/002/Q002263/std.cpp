#include <bits/stdc++.h>
using namespace std;
int main()
{
    string s, c;
    cin >> s >> c;
    int n = s.size(), last[3] = {-1, -1, -1}, p = n - 1;
    for (; p >= 0; --p)
    {
        int k = c[p] - '0';
        if (last[k] != -1 && s[p] < s[last[k]])
            break;
        last[k] = p;
    }
    if (p < 0)
    {
        cout << "NONE\n";
        return 0;
    }
    int j = n - 1;
    while (c[j] != c[p] || s[j] <= s[p])
        --j;
    swap(s[p], s[j]);
    string tail[3];
    for (int i = p + 1; i < n; ++i)
        tail[c[i] - '0'] += s[i];
    for (int i = p + 1; i < n; ++i)
    {
        string &v = tail[c[i] - '0'];
        s[i] = v.back();
        v.pop_back();
    }
    cout << s << "\n";
}
