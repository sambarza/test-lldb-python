#include <Python.h>

// A simple function: add(a, b)
static PyObject* my_add(PyObject* self, PyObject* args) {
    int a, b;
    if (!PyArg_ParseTuple(args, "ii", &a, &b)) {
        return NULL;  // error parsing arguments
    }
    return PyLong_FromLong(a + b);
}

// List of functions in this module
static PyMethodDef MyMethods[] = {
    {"add", my_add, METH_VARARGS, "Add two integers."},
    {NULL, NULL, 0, NULL}  // sentinel
};

// Module definition
static struct PyModuleDef mymodule = {
    PyModuleDef_HEAD_INIT,
    "_mymodule",     // module name (import _mymodule)
    "Example C extension",  // docstring
    -1,
    MyMethods
};

// Module initialization function
PyMODINIT_FUNC PyInit__mymodule(void) {
    return PyModule_Create(&mymodule);
}
