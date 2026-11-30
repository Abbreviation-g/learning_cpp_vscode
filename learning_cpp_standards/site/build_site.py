from pathlib import Path
import re

REPOSITORY_URL = "https://github.com/Abbreviation-g/learning_cpp_vscode"
PROJECT_ROOT = Path(__file__).resolve().parents[1]
README_PATH = PROJECT_ROOT / "README.md"
SITE_DIR = Path(__file__).resolve().parent
INDEX_PATH = SITE_DIR / "index.md"

content = README_PATH.read_text(encoding="utf-8")
source_link = f"{REPOSITORY_URL}/blob/main/learning_cpp_standards/"
content = re.sub(
    r"\\]\\(((?:cpp11|cpp11_mysql|cpp14|cpp17|cpp20|cpp23)/[^)]+\\.cpp)\\)",
    lambda match: f"]({source_link}{match.group(1)})",
    content,
)
content = content.replace(
    "## 工程目录",
    f"项目源码：[GitHub 仓库]({REPOSITORY_URL})。\\n\\n## 工程目录",
    1,
)

front_matter = """---
layout: default
title: C++ 标准特性学习工程
---

"""
INDEX_PATH.write_text(front_matter + content, encoding="utf-8")
