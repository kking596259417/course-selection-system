-- 选课系统 PostgreSQL 数据库结构
-- 与 PostgresCustodian 中的 ensureSchema() 保持一致，便于手工初始化与检查。

BEGIN;

CREATE TABLE IF NOT EXISTS students (
    student_id VARCHAR(20) PRIMARY KEY,
    name VARCHAR(50) NOT NULL,
    major VARCHAR(50) NOT NULL,
    grade INTEGER NOT NULL CHECK (grade BETWEEN 2000 AND 2100),
    class_name VARCHAR(50) NOT NULL
);

CREATE TABLE IF NOT EXISTS teachers (
    teacher_id VARCHAR(20) PRIMARY KEY,
    name VARCHAR(50) NOT NULL,
    title VARCHAR(50) NOT NULL,
    department VARCHAR(50) NOT NULL
);

CREATE TABLE IF NOT EXISTS secretaries (
    secretary_id VARCHAR(20) PRIMARY KEY,
    name VARCHAR(50) NOT NULL,
    department VARCHAR(50) NOT NULL
);

CREATE TABLE IF NOT EXISTS courses (
    course_code VARCHAR(20) PRIMARY KEY,
    name VARCHAR(100) NOT NULL,
    credits NUMERIC(3,1) NOT NULL CHECK (credits > 0),
    hours INTEGER NOT NULL CHECK (hours > 0),
    department VARCHAR(50) NOT NULL,
    description TEXT NOT NULL DEFAULT ''
);

CREATE TABLE IF NOT EXISTS teaching_tasks (
    task_id SERIAL PRIMARY KEY,
    course_code VARCHAR(20) NOT NULL REFERENCES courses(course_code) ON DELETE RESTRICT,
    teacher_id VARCHAR(20) NOT NULL REFERENCES teachers(teacher_id) ON DELETE RESTRICT,
    semester VARCHAR(20) NOT NULL,
    capacity INTEGER NOT NULL CHECK (capacity > 0),
    weekday INTEGER NOT NULL CHECK (weekday BETWEEN 1 AND 7),
    start_period INTEGER NOT NULL CHECK (start_period BETWEEN 1 AND 14),
    end_period INTEGER NOT NULL CHECK (end_period BETWEEN start_period AND 14),
    start_week INTEGER NOT NULL CHECK (start_week BETWEEN 1 AND 30),
    end_week INTEGER NOT NULL CHECK (end_week BETWEEN start_week AND 30),
    classroom VARCHAR(50) NOT NULL
);

CREATE TABLE IF NOT EXISTS enrollments (
    enrollment_id SERIAL PRIMARY KEY,
    student_id VARCHAR(20) NOT NULL REFERENCES students(student_id) ON DELETE RESTRICT,
    task_id INTEGER NOT NULL REFERENCES teaching_tasks(task_id) ON DELETE CASCADE,
    status VARCHAR(16) NOT NULL CHECK (status IN ('SELECTED', 'DROPPED', 'GRADED')),
    score NUMERIC(5,2) CHECK (score IS NULL OR (score >= 0 AND score <= 100)),
    selected_at TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP
);

CREATE UNIQUE INDEX IF NOT EXISTS uq_active_enrollment
    ON enrollments(student_id, task_id)
    WHERE status <> 'DROPPED';

COMMIT;
