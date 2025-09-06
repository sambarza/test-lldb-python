from setuptools import setup, Extension

module = Extension(
    "_mymodule",            # name of the module
    sources=["mymodule.c"], # our C source file
)

setup(
    name="mymodule",
    version="1.0",
    ext_modules=[module],
    py_modules=["main_mymodule"]
)
