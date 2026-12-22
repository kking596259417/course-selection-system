-- 演示数据，可通过 scripts/setup_db.sh 加载。

BEGIN;

INSERT INTO students(student_id, name, major, grade, class_name) VALUES
    ('S2025001', '张小明', '软件工程', 2025, '软件工程1班'),
    ('S2025002', '李小红', '软件工程', 2025, '软件工程1班'),
    ('S2025003', '王小明', '计算机科学与技术', 2025, '计科1班')
ON CONFLICT (student_id) DO NOTHING;

INSERT INTO teachers(teacher_id, name, title, department) VALUES
    ('T001', '李建国', '教授', '计算机科学学院'),
    ('T002', '王丽', '副教授', '计算机科学学院'),
    ('T003', '刘强', '讲师', '数学科学学院')
ON CONFLICT (teacher_id) DO NOTHING;

INSERT INTO secretaries(secretary_id, name, department) VALUES
    ('SEC001', '陈教务', '教务处')
ON CONFLICT (secretary_id) DO NOTHING;

INSERT INTO courses(course_code, name, credits, hours, department, description) VALUES
    ('CS101', '程序设计基础', 4.0, 64, '计算机科学学院', '面向大一新生的程序设计入门课程'),
    ('CS201', '数据结构', 4.0, 64, '计算机科学学院', '线性表、树、图等经典数据结构与算法'),
    ('MA101', '高等数学', 5.0, 80, '数学科学学院', '一元与多元微积分基础'),
    ('SE101', '软件工程导论', 3.0, 48, '计算机科学学院', '软件生命周期、需求、设计与测试方法'),
    ('CS301', '数据库原理', 3.0, 48, '计算机科学学院', '关系模型、SQL 与事务管理')
ON CONFLICT (course_code) DO NOTHING;

INSERT INTO teaching_tasks(task_id, course_code, teacher_id, semester, capacity,
                           weekday, start_period, end_period, start_week, end_week,
                           classroom) VALUES
    (1, 'CS101', 'T001', '2026-2027-1', 40, 1, 1, 2, 1, 16, 'A101'),
    (2, 'CS201', 'T002', '2026-2027-1', 35, 1, 3, 4, 1, 16, 'B203'),
    (3, 'MA101', 'T003', '2026-2027-1', 60, 2, 1, 2, 1, 16, 'A101'),
    (4, 'SE101', 'T002', '2026-2027-1', 30, 3, 5, 6, 1, 12, 'C305'),
    (5, 'CS301', 'T001', '2026-2027-1', 40, 4, 3, 4, 1, 16, 'B203'),
    (6, 'CS301', 'T003', '2026-2027-1', 50, 1, 1, 2, 1, 8, 'B203')
ON CONFLICT (task_id) DO NOTHING;

SELECT setval(pg_get_serial_sequence('teaching_tasks', 'task_id'),
              COALESCE((SELECT MAX(task_id) FROM teaching_tasks), 1), true);

INSERT INTO enrollments(student_id, task_id, status, score)
SELECT 'S2025002', 1, 'GRADED', 91.5
WHERE NOT EXISTS (
    SELECT 1 FROM enrollments
    WHERE student_id = 'S2025002' AND task_id = 1 AND status <> 'DROPPED'
);

INSERT INTO enrollments(student_id, task_id, status)
SELECT 'S2025003', 3, 'SELECTED'
WHERE NOT EXISTS (
    SELECT 1 FROM enrollments
    WHERE student_id = 'S2025003' AND task_id = 3 AND status <> 'DROPPED'
);

COMMIT;
