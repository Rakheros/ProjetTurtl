TEMPLATE = subdirs 
SUBDIRS += expressions
SUBDIRS += instructions
SUBDIRS += tortue.pro

tortue.file = tortue.pro # This specifies the .pro file to use
tortue.depends = instructions/instructions.pro expressions/expressions.pro