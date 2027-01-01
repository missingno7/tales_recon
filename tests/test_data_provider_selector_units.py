"""The writers of the palette callback index are looked for in the accepted sources."""
import data_provider_selector as selectors


def test_every_accepted_unit_is_read_once():
    owners={'src/scenes.c#second':[],'src/scenes.c#first':[],'src/recovered/alone.c':[]}
    assert selectors.source_units(owners)==['src/recovered/alone.c','src/scenes.c#first','src/scenes.c#second']
