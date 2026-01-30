#pragma once

#include <ctemplate/template.h>

#include "oj_model2.hpp"

namespace ns_view
{
    using namespace ns_model;

    const std::string template_path = "./template/";

    class View
    {
    public:
        void AllExpandHtml(const std::vector<Question> &questions, std::string *html)
        {
            // 获取路径
            std::string inhtml = template_path + "all_questions.html";
            // 生成数据字典
            ctemplate::TemplateDictionary root("all_questions");
            for (const auto &q : questions)
            {
                // 生成子字典
                ctemplate::TemplateDictionary *sub = root.AddSectionDictionary("question_list");
                sub->SetValue("number", q.number);
                sub->SetValue("name", q.name);
                sub->SetValue("star", q.star);
            }
            // 获取被渲染的页面
            ctemplate::Template *tp1 = ctemplate::Template::GetTemplate(inhtml, ctemplate::DO_NOT_STRIP);
            // 完成渲染
            tp1->Expand(html, &root);
        }
        void OneExpandHtml(const Question &q, std::string *html)
        {
            // 获取路径
            std::string inhtml = template_path + "one_question.html";
            // 生成数据字典
            ctemplate::TemplateDictionary root("one_question");
            root.SetValue("number",q.number);
            root.SetValue("name",q.name);
            root.SetValue("star",q.star);
            root.SetValue("desc",q.desc);
            root.SetValue("pre_code",q.header);
            // 获取被渲染的页面
            ctemplate::Template *tp1 = ctemplate::Template::GetTemplate(inhtml, ctemplate::DO_NOT_STRIP);
            // 完成渲染
            tp1->Expand(html, &root);
        }
    };
}