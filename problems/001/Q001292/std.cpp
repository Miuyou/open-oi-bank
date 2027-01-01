#include <bits/stdc++.h>
using namespace std;
int cnt[3];
int main()
{
    string p, s;
    getline(cin, p);
    getline(cin, s);
    for (char &c : s)
        c = tolower(c);
    for (char &c : p)
        c = tolower(c);
    int n = s.size(), m = p.size();
    for (int i = 0; i + m <= n; ++i)
    {
        if (s.compare(i, m, p))
            continue;
        bool l = i > 0 && isalpha(s[i - 1]);
        bool r = i + m < n && isalpha(s[i + m]);
        ++cnt[l + r];
    }
    cout << cnt[0] << " " << cnt[1] << " " << cnt[2];
}
