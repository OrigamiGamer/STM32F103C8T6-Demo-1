#ifndef REG_TABLE_H
#define REG_TABLE_H

// Ensure REG_TABLE unsigned.
#define BOOL_TABLE_REG_SET(REG_TABLE, INDEX, BOOL)       \
    do                                                   \
    {                                                    \
        (REG_TABLE) = ((REG_TABLE) & ~(1U << (INDEX))) | \
                      (((BOOL) ? 1U : 0U) << (INDEX));   \
    } while (0)

#define BOOL_TABLE_REG_READ(REG_TABLE, INDEX) (((REG_TABLE) >> (INDEX)) & 1U)

// Index
#define INDEX_BEGIN 0U

// Bool
#define FALSE 0U
#define TRUE 1U

#endif /* REG_TABLE_H */
