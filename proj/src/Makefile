# name of the program (Minix service)
PROG=proj

.PATH: ${.CURDIR}/controllers/
.PATH: ${.CURDIR}/controllers/KBC
.PATH: ${.CURDIR}/controllers/mouse
.PATH: ${.CURDIR}/controllers/video
.PATH: ${.CURDIR}/controllers/timer
.PATH: ${.CURDIR}/model/
.PATH: ${.CURDIR}/view/
.PATH: ${.CURDIR}/utils/
.PATH: ${.CURDIR}/modes/

# source code files to be compiled
SRCS = 	main.c timer.c utils.c video.c KBC.c keyboard.c mouse.c modes.c guess_mode.c

# additional compilation flags
# "-Wall -Wextra -Werror -I . -std=c11 -Wno-unused-parameter" are already set
CFLAGS += -pedantic -D_LCOM_OPTIMIZED_ -O2

# list of library dependencies (for Lab 2, only LCF library)
DPADD += ${LIBLCF}
LDADD += -Wall -llcf -lxpm -llm

# include LCOM's makefile that does all the "heavy lifting"
.include <minix.lcom.mk>