
# Why the mymodule?
Problems importing lldb, returning :
```
Traceback (most recent call last):
  File "/Library/Developer/CommandLineTools/Library/PrivateFrameworks/LLDB.framework/Resources/Python/lldb/__init__.py", line 40, in <module>
    import _lldb
ModuleNotFoundError: No module named '_lldb'

During handling of the above exception, another exception occurred:

Traceback (most recent call last):
  File "./test-lldb-python/main.py", line 1, in <module>
    import lldb
  File "/Library/Developer/CommandLineTools/Library/PrivateFrameworks/LLDB.framework/Resources/Python/lldb/__init__.py", line 44, in <module>
    from . import _lldb
ImportError: cannot import name '_lldb' from partially initialized module 'lldb' (most likely due to a circular import) (/Library/Developer/CommandLineTools/Library/PrivateFrameworks/LLDB.framework/Resources/Python/lldb/__init__.py)
```

Used mymodule just to learning import of C code in Python...

# How to compile mymodule
`python3 setup.py build_ext --inplace`

This will create a file in the current folder with this naming convention:  
`[module name defined in setup.py].cpython-[python3 version used to compile]-[machine, darwin on macos].so`

example of file name:  
`_mymodule.cpython-39-darwin.so`


# How to test the use of lldb?
! Today, in this moment, this works only with python 3.9.6 with 3.9.11 it crash with EXC_BAD_ACCESS !

```
export PYTHONPATH=$(lldb -P)
python3 main.py
```

## Why 3.9.6?
The import of the lldb module loads the `__init__.py` file in `$(lldb -P)/lldb` folder.  
The file contains the load of the shared library with:
```(python)
try:
    # Try an absolute import first.  If we're being loaded from lldb,
    # _lldb should be a built-in module.
    import _lldb
except ImportError:
    # Relative import should work if we are being loaded by Python.
    from . import _lldb
```

In the same folder there is this symlink:
_lldb.cpython-39-darwin.so@ -> ../../../LLDB

This code here crash with 3.9.11