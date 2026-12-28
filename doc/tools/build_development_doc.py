#!/usr/bin/env python3
"""把 doc/ 下的 Markdown 文档汇总为 Word 开发文档。"""

import re
from pathlib import Path

from PIL import Image
from docx import Document
from docx.enum.section import WD_SECTION
from docx.enum.table import WD_TABLE_ALIGNMENT
from docx.enum.text import WD_ALIGN_PARAGRAPH
from docx.oxml import OxmlElement
from docx.oxml.ns import qn
from docx.shared import Inches, Pt, RGBColor


ROOT = Path(__file__).resolve().parents[2]
DOC_DIR = ROOT / "doc"
OUTPUT = DOC_DIR / "软件工程综合实训1_开发文档.docx"

BODY_FONT = "宋体"
HEADING_FONT = "微软雅黑"
CODE_FONT = "Consolas"

NAVY = RGBColor(0x0F, 0x25, 0x40)
BLUE = RGBColor(0x1F, 0x6F, 0xEB)
GRAY = RGBColor(0x5B, 0x6B, 0x7C)
LIGHT_GRAY = "F2F4F7"

DOCUMENTS = [
    "01_需求分析.md",
    "02_业务逻辑说明.md",
    "03_UML类模型.md",
    "04_架构设计.md",
    "05_数据库设计.md",
    "06_部署与运行.md",
    "07_测试报告.md",
    "08_团队分工与版本控制.md",
    "09_展示与录制脚本.md",
]

IMAGE_RE = re.compile(r"^\s*!\[(.*?)\]\((.*?)\)\s*$")
INLINE_RE = re.compile(r"(\*\*[^*]+\*\*|`[^`]+`|\[[^\]]+\]\([^)]+\))")


def set_run_font(run, name=BODY_FONT, size=None, bold=None, italic=None, color=None):
    run.font.name = name
    rpr = run._element.get_or_add_rPr()
    rfonts = rpr.get_or_add_rFonts()
    rfonts.set(qn("w:ascii"), name)
    rfonts.set(qn("w:hAnsi"), name)
    rfonts.set(qn("w:eastAsia"), name)
    if size is not None:
        run.font.size = Pt(size)
    if bold is not None:
        run.font.bold = bold
    if italic is not None:
        run.font.italic = italic
    if color is not None:
        run.font.color.rgb = color


def set_style_font(style, name, size=None, bold=None, color=None):
    style.font.name = name
    rpr = style.element.get_or_add_rPr()
    rfonts = rpr.get_or_add_rFonts()
    rfonts.set(qn("w:ascii"), name)
    rfonts.set(qn("w:hAnsi"), name)
    rfonts.set(qn("w:eastAsia"), name)
    if size is not None:
        style.font.size = Pt(size)
    if bold is not None:
        style.font.bold = bold
    if color is not None:
        style.font.color.rgb = color


def shade_paragraph(paragraph, fill):
    ppr = paragraph._p.get_or_add_pPr()
    shd = OxmlElement("w:shd")
    shd.set(qn("w:val"), "clear")
    shd.set(qn("w:color"), "auto")
    shd.set(qn("w:fill"), fill)
    ppr.append(shd)


def shade_cell(cell, fill):
    tc_pr = cell._tc.get_or_add_tcPr()
    shd = OxmlElement("w:shd")
    shd.set(qn("w:val"), "clear")
    shd.set(qn("w:color"), "auto")
    shd.set(qn("w:fill"), fill)
    tc_pr.append(shd)


def add_inline(paragraph, text, size=11, color=None, bold_default=False):
    position = 0
    for match in INLINE_RE.finditer(text):
        if match.start() > position:
            run = paragraph.add_run(text[position : match.start()])
            set_run_font(run, BODY_FONT, size, bold_default, color=color)
        token = match.group(0)
        if token.startswith("**") and token.endswith("**"):
            run = paragraph.add_run(token[2:-2])
            set_run_font(run, BODY_FONT, size, True, color=color)
        elif token.startswith("`") and token.endswith("`"):
            run = paragraph.add_run(token[1:-1])
            set_run_font(run, CODE_FONT, size - 0.5, False, color=RGBColor(0x1F, 0x4E, 0x79))
        else:
            link_text = re.sub(r"^\[(.*?)\].*$", r"\1", token)
            run = paragraph.add_run(link_text)
            set_run_font(run, BODY_FONT, size, bold_default, color=color)
        position = match.end()
    if position < len(text):
        run = paragraph.add_run(text[position:])
        set_run_font(run, BODY_FONT, size, bold_default, color=color)


def strip_markdown(text):
    text = re.sub(r"\*\*(.+?)\*\*", r"\1", text)
    text = text.replace("`", "")
    text = re.sub(r"\[([^\]]+)\]\([^)]+\)", r"\1", text)
    return text


def add_page_number(paragraph):
    run = paragraph.add_run()
    begin = OxmlElement("w:fldChar")
    begin.set(qn("w:fldCharType"), "begin")
    instruction = OxmlElement("w:instrText")
    instruction.set(qn("xml:space"), "preserve")
    instruction.text = " PAGE "
    end = OxmlElement("w:fldChar")
    end.set(qn("w:fldCharType"), "end")
    run._r.append(begin)
    run._r.append(instruction)
    run._r.append(end)
    set_run_font(run, BODY_FONT, 9, color=GRAY)


def add_image(doc, alt, path, max_width=6.2, max_height=6.4):
    if not path.exists():
        paragraph = doc.add_paragraph()
        run = paragraph.add_run(f"[缺少图片: {path}]")
        set_run_font(run, BODY_FONT, 10, color=GRAY)
        return
    with Image.open(path) as image:
        width, height = image.size
    ratio = width / height
    final_width = max_width
    final_height = final_width / ratio
    if final_height > max_height:
        final_height = max_height
        final_width = final_height * ratio
    paragraph = doc.add_paragraph()
    paragraph.alignment = WD_ALIGN_PARAGRAPH.CENTER
    run = paragraph.add_run()
    run.add_picture(str(path), width=Inches(final_width))
    caption = doc.add_paragraph()
    caption.alignment = WD_ALIGN_PARAGRAPH.CENTER
    run = caption.add_run(alt)
    set_run_font(run, BODY_FONT, 9, italic=True, color=GRAY)
    caption.paragraph_format.space_after = Pt(8)


def add_table(doc, table_lines):
    rows = []
    for line in table_lines:
        cells = [cell.strip() for cell in line.strip().strip("|").split("|")]
        rows.append(cells)
    if len(rows) < 2:
        return
    header = [strip_markdown(cell) for cell in rows[0]]
    body = [[strip_markdown(cell) for cell in row] for row in rows[2:]]
    column_count = len(header)
    table = doc.add_table(rows=1, cols=column_count)
    table.style = "Table Grid"
    table.alignment = WD_TABLE_ALIGNMENT.CENTER
    table.autofit = True

    header_cells = table.rows[0].cells
    for index, value in enumerate(header):
        cell = header_cells[index]
        shade_cell(cell, "DCE6F1")
        paragraph = cell.paragraphs[0]
        paragraph.paragraph_format.space_after = Pt(0)
        run = paragraph.add_run(value)
        set_run_font(run, BODY_FONT, 9, bold=True, color=NAVY)

    for row in body:
        cells = table.add_row().cells
        for index, value in enumerate(row[:column_count]):
            paragraph = cells[index].paragraphs[0]
            paragraph.paragraph_format.space_after = Pt(0)
            run = paragraph.add_run(value)
            set_run_font(run, BODY_FONT, 9, color=RGBColor(0x1F, 0x2A, 0x37))

    spacer = doc.add_paragraph()
    spacer.paragraph_format.space_after = Pt(4)


def add_code_block(doc, lines):
    paragraph = doc.add_paragraph()
    paragraph.paragraph_format.space_before = Pt(4)
    paragraph.paragraph_format.space_after = Pt(8)
    paragraph.paragraph_format.line_spacing = 1.0
    shade_paragraph(paragraph, LIGHT_GRAY)
    for index, line in enumerate(lines):
        run = paragraph.add_run(line)
        set_run_font(run, CODE_FONT, 8.5, color=RGBColor(0x1F, 0x2A, 0x37))
        if index < len(lines) - 1:
            run.add_break()


def is_block_start(line):
    stripped = line.strip()
    if not stripped:
        return True
    if stripped.startswith(("```", "#", "|", ">")) or stripped == "---":
        return True
    if IMAGE_RE.match(line):
        return True
    if re.match(r"^\s*[-*]\s+", line):
        return True
    if re.match(r"^\s*\d+\.\s+", line):
        return True
    return False


def convert_markdown(doc, path, first=False):
    if not first:
        doc.add_page_break()
    lines = path.read_text(encoding="utf-8").splitlines()
    index = 0
    while index < len(lines):
        line = lines[index]
        stripped = line.strip()

        if stripped.startswith("```"):
            index += 1
            code_lines = []
            while index < len(lines) and not lines[index].strip().startswith("```"):
                code_lines.append(lines[index])
                index += 1
            index += 1
            add_code_block(doc, code_lines)
            continue

        if not stripped:
            index += 1
            continue

        if stripped == "---":
            index += 1
            continue

        heading = re.match(r"^(#{1,3})\s+(.*)$", line)
        if heading:
            level = len(heading.group(1))
            text = strip_markdown(heading.group(2))
            paragraph = doc.add_heading(level=level)
            run = paragraph.add_run(text)
            set_run_font(run, HEADING_FONT, 20 - level * 2, True, color=NAVY)
            paragraph.paragraph_format.space_before = Pt(10 if level > 1 else 0)
            paragraph.paragraph_format.space_after = Pt(6)
            index += 1
            continue

        if (
            index < len(lines)
            and lines[index].strip().startswith("|")
            and index + 1 < len(lines)
            and re.match(r"^\s*\|[\s:\-|]+\|\s*$", lines[index + 1])
        ):
            table_lines = []
            while index < len(lines) and lines[index].strip().startswith("|"):
                table_lines.append(lines[index])
                index += 1
            add_table(doc, table_lines)
            continue

        image = IMAGE_RE.match(line)
        if image:
            alt = strip_markdown(image.group(1))
            relative = image.group(2)
            add_image(doc, alt, (path.parent / relative).resolve())
            index += 1
            continue

        if stripped.startswith(">"):
            paragraph = doc.add_paragraph()
            paragraph.paragraph_format.left_indent = Inches(0.3)
            paragraph.paragraph_format.space_after = Pt(6)
            run = paragraph.add_run(stripped.lstrip("> ").strip())
            set_run_font(run, BODY_FONT, 10, italic=True, color=GRAY)
            index += 1
            continue

        bullet = re.match(r"^\s*[-*]\s+(.*)$", line)
        if bullet:
            parts = [bullet.group(1)]
            index += 1
            while index < len(lines) and not is_block_start(lines[index]):
                parts.append(lines[index].strip())
                index += 1
            paragraph = doc.add_paragraph(style="List Bullet")
            paragraph.paragraph_format.space_after = Pt(3)
            add_inline(paragraph, "".join(parts), 11)
            continue

        numbered = re.match(r"^\s*\d+\.\s+.*$", line)
        if numbered:
            parts = [stripped]
            index += 1
            while index < len(lines) and not is_block_start(lines[index]):
                parts.append(lines[index].strip())
                index += 1
            paragraph = doc.add_paragraph()
            paragraph.paragraph_format.left_indent = Inches(0.35)
            paragraph.paragraph_format.first_line_indent = Inches(-0.25)
            paragraph.paragraph_format.space_after = Pt(3)
            add_inline(paragraph, "".join(parts), 11)
            continue

        parts = [stripped]
        index += 1
        while index < len(lines) and not is_block_start(lines[index]):
            parts.append(lines[index].strip())
            index += 1
        paragraph = doc.add_paragraph()
        paragraph.paragraph_format.space_after = Pt(6)
        paragraph.paragraph_format.line_spacing = 1.25
        add_inline(paragraph, "".join(parts), 11)


def add_title_page(doc):
    paragraph = doc.add_paragraph()
    paragraph.alignment = WD_ALIGN_PARAGRAPH.CENTER
    paragraph.paragraph_format.space_before = Pt(60)
    run = paragraph.add_run("重庆师范大学")
    set_run_font(run, HEADING_FONT, 16, True, color=NAVY)

    paragraph = doc.add_paragraph()
    paragraph.alignment = WD_ALIGN_PARAGRAPH.CENTER
    paragraph.paragraph_format.space_before = Pt(40)
    run = paragraph.add_run("软件工程综合实训 1")
    set_run_font(run, HEADING_FONT, 24, True, color=NAVY)

    paragraph = doc.add_paragraph()
    paragraph.alignment = WD_ALIGN_PARAGRAPH.CENTER
    paragraph.paragraph_format.space_before = Pt(18)
    run = paragraph.add_run("选课系统 开发文档")
    set_run_font(run, HEADING_FONT, 32, True, color=BLUE)

    paragraph = doc.add_paragraph()
    paragraph.alignment = WD_ALIGN_PARAGRAPH.CENTER
    paragraph.paragraph_format.space_before = Pt(12)
    run = paragraph.add_run("基于四层架构与代管者模式的 C++ 选课系统")
    set_run_font(run, BODY_FONT, 14, False, color=GRAY)

    paragraph = doc.add_paragraph()
    paragraph.alignment = WD_ALIGN_PARAGRAPH.CENTER
    paragraph.paragraph_format.space_before = Pt(70)
    run = paragraph.add_run("课程性质：选修    考核方式：考查    专业：软件工程    年级：2025 级 本科")
    set_run_font(run, BODY_FONT, 10, color=GRAY)

    paragraph = doc.add_paragraph()
    paragraph.alignment = WD_ALIGN_PARAGRAPH.CENTER
    run = paragraph.add_run("小组成员：张明（组长）、李华、王芳")
    set_run_font(run, BODY_FONT, 12, False, color=NAVY)

    paragraph = doc.add_paragraph()
    paragraph.alignment = WD_ALIGN_PARAGRAPH.CENTER
    run = paragraph.add_run("最终版本：v1.0.0    日期：2026 年 12 月")
    set_run_font(run, BODY_FONT, 11, False, color=GRAY)

    paragraph = doc.add_paragraph()
    paragraph.alignment = WD_ALIGN_PARAGRAPH.CENTER
    paragraph.paragraph_format.space_before = Pt(24)
    run = paragraph.add_run("Git 分支：dev（开发 + doc/） / release（发布） / main")
    set_run_font(run, BODY_FONT, 10, False, color=GRAY)

    doc.add_page_break()
    paragraph = doc.add_paragraph()
    run = paragraph.add_run("文档说明")
    set_run_font(run, HEADING_FONT, 18, True, color=NAVY)
    paragraph = doc.add_paragraph()
    run = paragraph.add_run(
        "本文档汇总需求分析、业务逻辑、UML 类模型、架构设计、数据库设计、部署运行、测试报告、"
        "团队分工与版本控制、展示与录制说明，用于课程考核提交。各章节同时以 Markdown 形式保存在 "
        "doc/ 目录中，便于在 GitHub 上阅读和持续维护。"
    )
    set_run_font(run, BODY_FONT, 11)
    paragraph.paragraph_format.line_spacing = 1.3

    paragraph = doc.add_paragraph()
    run = paragraph.add_run("文档清单")
    set_run_font(run, HEADING_FONT, 15, True, color=NAVY)
    paragraph.paragraph_format.space_before = Pt(18)

    entries = [
        ("01", "需求分析", "角色、用例、功能与非功能需求"),
        ("02", "业务逻辑说明", "业务规则、状态模型、交互模型文字说明"),
        ("03", "UML 类模型", "领域类图、关系说明、模型—代码对应关系"),
        ("04", "架构设计", "四层架构、代管者模式、关键设计决策"),
        ("05", "数据库设计", "表结构、约束、索引与对象映射"),
        ("06", "部署与运行", "数据库初始化、构建、应用菜单部署、故障排查"),
        ("07", "测试报告", "单元测试、PostgreSQL 集成测试、边界测试"),
        ("08", "团队分工与版本控制", "成员分工、Git 分支与提交统计"),
        ("09", "展示与录制脚本", "PPT 提纲、演示视频分镜、OBS 录制建议"),
    ]
    for number, title, description in entries:
        paragraph = doc.add_paragraph()
        paragraph.paragraph_format.left_indent = Inches(0.25)
        paragraph.paragraph_format.space_after = Pt(4)
        run = paragraph.add_run(f"{number}  ")
        set_run_font(run, CODE_FONT, 11, True, color=BLUE)
        run = paragraph.add_run(title)
        set_run_font(run, BODY_FONT, 11, True, color=NAVY)
        run = paragraph.add_run(f"  —  {description}")
        set_run_font(run, BODY_FONT, 10, color=GRAY)


def configure_document():
    doc = Document()
    section = doc.sections[0]
    section.page_width = Inches(8.27)
    section.page_height = Inches(11.69)
    section.top_margin = Inches(0.8)
    section.bottom_margin = Inches(0.8)
    section.left_margin = Inches(0.85)
    section.right_margin = Inches(0.85)

    set_style_font(doc.styles["Normal"], BODY_FONT, 11)
    set_style_font(doc.styles["Heading 1"], HEADING_FONT, 18, True, NAVY)
    set_style_font(doc.styles["Heading 2"], HEADING_FONT, 15, True, NAVY)
    set_style_font(doc.styles["Heading 3"], HEADING_FONT, 13, True, NAVY)
    set_style_font(doc.styles["List Bullet"], BODY_FONT, 11)

    footer = section.footer
    paragraph = footer.paragraphs[0]
    paragraph.alignment = WD_ALIGN_PARAGRAPH.CENTER
    run = paragraph.add_run("选课系统开发文档 · 软件工程综合实训 1    ")
    set_run_font(run, BODY_FONT, 9, color=GRAY)
    add_page_number(paragraph)

    doc.core_properties.title = "选课系统 开发文档"
    doc.core_properties.subject = "软件工程综合实训 1"
    doc.core_properties.author = "张明、李华、王芳"
    doc.core_properties.comments = "基于四层架构与代管者模式的 C++ 选课系统"
    return doc


def main():
    doc = configure_document()
    add_title_page(doc)
    for index, name in enumerate(DOCUMENTS):
        path = DOC_DIR / name
        if not path.exists():
            continue
        convert_markdown(doc, path, first=(index == 0))
    OUTPUT.parent.mkdir(parents=True, exist_ok=True)
    doc.save(OUTPUT)
    print(f"已生成 {OUTPUT}（{len(doc.paragraphs)} 个段落，{len(doc.tables)} 个表格）")


if __name__ == "__main__":
    main()
