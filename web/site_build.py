"""两种阅读方式共用数据。站点只从已核对过的目录和题目字段生成。"""

import base64
import gzip
import hashlib
import json
import re
import tempfile
from pathlib import Path
from urllib.parse import urlsplit

if __package__:
    from .study import practice_goals
else:
    from study import practice_goals


def json_text(obj):
    # JSON 嵌在 script 元素中时，正文中的标签不能结束该元素。
    return json.dumps(obj, ensure_ascii=False, separators=(",", ":"), allow_nan=False).replace("<", "\\u003c")


def mirrors(web):
    data = json.loads((web / "mirrors.json").read_text(encoding="utf-8"))
    hosts = {"google_drive": "drive.google.com", "quark": "pan.quark.cn"}
    if set(data) != set(hosts) | {"quark_code"} or any(type(v) is not str for v in data.values()):
        raise ValueError("网盘配置须包含两个链接和夸克提取码，暂时没有的填空字符串")
    for key, host in hosts.items():
        url = data[key]
        if not url:
            continue
        parts = urlsplit(url)
        if (
            parts.scheme != "https"
            or parts.netloc != host
            or not parts.path.strip("/")
            or re.search(r'[\s"<>\\\x00-\x1f]', url)
        ):
            raise ValueError(f"{key} 需要 {host} 的 HTTPS 分享链接")
    if data["quark_code"] and (
        not data["quark"] or not re.fullmatch(r"[A-Za-z0-9]{1,16}", data["quark_code"])
    ):
        raise ValueError("请核对夸克分享链接与提取码")
    return data


def render(web, values):
    html = (web / "view.html").read_text(encoding="utf-8")
    tags = re.findall(r"%%([A-Z_]+)%%", html)
    if sorted(tags) != sorted(values):
        raise ValueError("网页模板与生成参数不一致")
    return re.sub(r"%%([A-Z_]+)%%", lambda m: values[m[1]], html)


def landing(index):
    """首页只显示分阶段的题组数和缺口。跨科引用不重复计数，初赛按一篇文章展示。"""
    tree = index["learning"]
    items = index["items"]
    placement = {}
    for stage, subjects in index["stageIndex"].items():
        for area in subjects.values():
            for leaf in area.values():
                for core in leaf:
                    if core in placement or core not in items or items[core]["core"] != core:
                        raise ValueError(f"{core} 的学习阶段重复或核心题无效")
                    placement[core] = str(stage)
    counts = {str(s): [0, 0] for s in index["stages"]}
    counts["reading"] = [0, 0]
    for q, item in items.items():
        stage = placement.get(item["core"])
        if stage not in counts:
            raise ValueError(f"{q} 缺少学习阶段")
        counts[stage][int(q != item["core"])] += 1
    reading = tree["reading"]
    sections = {s: [k for k in row if k != reading] for s, row in tree["sections"].items()}
    practice = [node for _, _, node in practice_goals(tree)]
    cores = len(placement)
    return {
        "stages": index["stages"],
        "subjects": {k: name for k, name in index["subjects"].items() if k != reading},
        "sections": {s: keys for s, keys in sections.items() if keys},
        "rows": [[str(s), *counts[str(s)]] for s in index["stages"]],
        "total": len(items),
        "archive": sum(counts["reading"]),
        "cores": cores,
        "variants": len(items) - cores,
        "goals": len(practice),
        "gaps": sum("need" in row for row in practice),
    }


def notices(web):
    return ((web / "vendor/katex/LICENSE").read_text(encoding="utf-8") +
            "\nKaTeX fonts\n" + (web.parent / "LICENSES/KaTeX-fonts.txt").read_text(encoding="utf-8"))


def write_site(out, web, index, chapters):
    """所有资源使用相对路径，兼容项目页 /open-oi-bank/。不复制工作区或数据目录。"""

    def put(path, body):
        data = body.encode("utf-8") if isinstance(body, str) else body
        path = out / path
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(data)

    def packed(name, obj):
        raw = json.dumps(obj, ensure_ascii=False, separators=(",", ":"), allow_nan=False).encode()
        data = gzip.compress(raw, compresslevel=6, mtime=0)
        digest = hashlib.sha256(data).hexdigest()[:16]
        put(f"assets/{name}.{digest}.bin", data)
        return digest

    def asset(name, text):
        tag = hashlib.sha256(text.encode("utf-8")).hexdigest()[:16]
        path = f"assets/{name}.{tag}.js"
        put(path, text)
        return path

    ready = {q: dict(item) for q, item in index["items"].items()}
    seen = set()
    for k, encoded in chapters.items():
        files = json.loads(gzip.decompress(base64.b64decode(encoded, validate=True)))
        for q, fields in files.items():
            if not re.fullmatch(r"Q[0-9]{6}", q) or q in seen or ready[q]["k"] != k:
                raise ValueError(f"{q} 题目重复或归档不一致")
            seen.add(q)
            if not isinstance(fields, list) or len(fields) != 4 or not all(isinstance(x, str) for x in fields):
                raise ValueError(f"{q} 网页内容数量不符")
            ready[q]["body"] = packed(f"read/{q[1:4]}/{q}", fields)
    if seen != ready.keys():
        raise ValueError("静态站点题号不完整")

    katex = web / "vendor" / "katex"
    css = (katex / "katex.min.css").read_text(encoding="utf-8")
    used = set()

    def font(match):
        file = match[1]
        if not re.fullmatch(r"fonts/KaTeX_[a-zA-Z0-9-]+\.woff2", file):
            raise ValueError("字体路径无效")
        used.add(file)
        return f'src:url({file}) format("woff2")'

    css = re.sub(r"src:url\((fonts/[\w-]+\.woff2)\)[^}]+", font, css)
    if not used or ".ttf" in css or ".woff)" in css:
        raise ValueError("站点字体未正确处理")
    for file in used:
        put("assets/" + file, (katex / file).read_bytes())
    put("assets/katex.min.css", css)
    license_text = notices(web)
    put("assets/KaTeX-LICENSE.txt", license_text)
    for name, text in index.get("licenses", {}).items():
        if not re.fullmatch(r"[A-Za-z0-9.-]+\.(txt|md)", name):
            raise ValueError("许可文件名异常")
        put("licenses/" + name, text)
    app = asset("app", (web / "app.js").read_text(encoding="utf-8"))
    config = {
        "mode": "pages",
        "scope": index.get("scope", "internal_only"),
        "mirrors": mirrors(web),
        "snapshot": index["snapshot"],
        "catalog": packed("catalog", {**index, "items": ready}),
        "katex": asset("katex", (katex / "katex.min.js").read_text(encoding="utf-8")),
        "home": landing(index),
    }
    put(
        "index.html",
        render(
            web,
            {
                "CSP": "default-src 'none'; script-src 'self'; style-src 'self' 'unsafe-inline'; connect-src 'self'; "
                "font-src 'self'; img-src 'self' data:; base-uri 'none'; form-action 'none'; object-src 'none'",
                "KATEX_CSS": "",
                "STYLE": (web / "style.css").read_text(encoding="utf-8"),
                "DISTRIBUTION": json_text(config),
                "KATEX_LICENSE": license_text,
                "INDEX": "",
                "CHAPTERS": "{}",
                "SCRIPTS": f'<script src="{app}"></script>',
            },
        ),
    )
    put(".nojekyll", "")
    robots = "Allow: /" if config["scope"] == "self_test" else "Disallow: /"
    put("robots.txt", f"User-agent: *\n{robots}\n")
    return config


def build_site(output, web, index, pages):
    """只在新目录生成静态候选，避免误盖已有的站点或版本库。"""
    target = Path(output).absolute()
    if target.exists() or target.is_symlink():
        raise ValueError("站点目录已存在，请为本次构建指定新的目录")
    target.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=target.parent) as tmp:
        staging = Path(tmp) / "site"
        write_site(staging, web, index, pages)
        staging.rename(target)
    print("站点候选", target, len(index["items"]), "题")
