"""An address has the identity of a cell only inside the cell as it is declared."""
from function_compare import declared_bounds,target_identity


def test_every_dimension_of_an_array_counts():
    bounds=declared_bounds('extern int G_h01_0010[3][4];\nextern char *G_h01_0040[2];\nextern unsigned char G_h01_0050;\n',2)
    assert bounds=={'_G_h01_0010':24,'_G_h01_0040':8,'_G_h01_0050':1}
    symbols=[dict(name='_G_h01_0010',hunk=1,offset=100)]
    assert target_identity(1,123,symbols,bounds)==dict(hunk=1,offset=0x10+23,symbol='_G_h01_0010',addend=23)
    assert target_identity(1,124,symbols,bounds) is None
